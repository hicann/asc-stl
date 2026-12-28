/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "numeric_types.hpp"
#include <asc/std/algorithm>
#include <asc/std/functional>
#include <asc/std/numeric>
#include <simt_api/device_warp_functions.h>
#include <simt_api/device_sync_functions.h>

namespace numeric_bench {

struct Maximum {
    asc_stl_lib_api int operator()(int a, int b) const
    {
        return a < b ? b : a;
    }
};
struct Twice {
    asc_stl_lib_api int operator()(int x) const
    {
        return 2 * x;
    }
};
struct PlusOne {
    asc_stl_lib_api int operator()(int x) const
    {
        return x + 1;
    }
};

template <Op Operation>
asc_stl_lib_api int combine(int left, int right)
{
    if constexpr (Operation == Op::exclusive_max || Operation == Op::inclusive_max)
        return Maximum{}(left, right);
    else
        return left + right;
}

template <Op Operation>
__global__ void chunk_totals(const int* in, int* totals, int n, int width)
{
    const int lane = blockIdx.x * blockDim.x + threadIdx.x;
    const int begin = lane * width;
    if (begin >= n)
        return;
    const int end = asc::std::min(begin + width, n);
    int total = (Operation == Op::exclusive_max || Operation == Op::inclusive_max) ? (-2147483647 - 1) : 0;
    for (int i = begin; i < end; ++i) {
        const int term =
            (Operation == Op::transform_inclusive || Operation == Op::transform_exclusive) ? 2 * in[i] : in[i];
        total = combine<Operation>(total, term);
    }
    totals[lane] = total;
}

template <Op Operation>
__global__ void prefix_chunks(const int* totals, int* offsets, int count, int init)
{
    // Each of the eight warps owns one contiguous range. Lanes read each
    // 32-element strip together, both for the range total and its final scan.
    __ubuf__ int warp_carry[8];
    const int warp = threadIdx.x / 32;
    const int lane = threadIdx.x % 32;
    const int warp_width = (count + 255) / 256 * 32;
    const int begin = warp * warp_width;
    const int end = asc::std::min(begin + warp_width, count);
    constexpr bool is_max = Operation == Op::exclusive_max || Operation == Op::inclusive_max;
    const int identity = is_max ? (-2147483647 - 1) : 0;
    int total = identity;
    for (int i = begin + lane; i < end; i += 32)
        total = combine<Operation>(total, totals[i]);
    for (int delta = 16; delta > 0; delta /= 2) {
        const int other = asc_shfl_down(total, delta, 32);
        if (lane + delta < 32)
            total = combine<Operation>(total, other);
    }
    if (lane == 0)
        warp_carry[warp] = total;
    asc_syncthreads();
    if (warp == 0) {
        int sum = lane < 8 ? warp_carry[lane] : identity;
        for (int delta = 1; delta < 8; delta *= 2) {
            const int prior = asc_shfl_up(sum, delta, 32);
            if (lane >= delta)
                sum = combine<Operation>(prior, sum);
        }
        const int prior = asc_shfl_up(sum, 1, 32);
        if (lane < 8)
            warp_carry[lane] = lane == 0 ? init : combine<Operation>(init, prior);
    }
    asc_syncthreads();
    int carry = warp_carry[warp];
    for (int first = begin; first < end; first += 32) {
        const int pos = first + lane;
        int value = pos < end ? totals[pos] : identity;
        for (int delta = 1; delta < 32; delta *= 2) {
            const int prior = asc_shfl_up(value, delta, 32);
            if (lane >= delta)
                value = combine<Operation>(prior, value);
        }
        const int prior = asc_shfl_up(value, 1, 32);
        if (pos < end)
            offsets[pos] = lane == 0 ? carry : combine<Operation>(carry, prior);
        carry = combine<Operation>(carry, asc_shfl(value, 31, 32));
    }
}

template <Op Operation, class Algorithm>
__global__ void scan_with_prefix(const int* in, int* out, const int* offsets, int n, int width, Form form)
{
    const int lane = blockIdx.x * blockDim.x + threadIdx.x;
    const int begin = lane * width;
    if (begin >= n)
        return;
    const int end = asc::std::min(begin + width, n);
    const int carry = offsets[lane];
    Algorithm{}(in + begin, in + end, out + begin, form, carry);
    // The no-init inclusive overloads produce local prefixes, which need a carry.
    if constexpr (Operation == Op::inclusive || Operation == Op::inclusive_max ||
        Operation == Op::transform_inclusive) {
        if (form != Form::with_init)
            for (int i = begin; i < end; ++i)
                out[i] = combine<Operation>(carry, out[i]);
    }
}

template <Op Operation, class Algorithm>
void launch_scan(const int* in, int* out, int* partial, int n, Form form, void* stream)
{
    const int desired = (n + 63) / 64;
    const int limit = desired < max_segments ? desired : max_segments;
    const int width = (n + limit - 1) / limit;
    const int count = (n + width - 1) / width;
    const int blocks = (count + 255) / 256;
    const int init =
        exclusive(Operation) || form == Form::with_init ? 42 : (maximum(Operation) ? (-2147483647 - 1) : 0);
    int* offsets = partial + max_segments;
    chunk_totals<Operation><<<blocks, 256, 0, stream>>>(in, partial, n, width);
    prefix_chunks<Operation><<<1, 256, 0, stream>>>(partial, offsets, count, init);
    scan_with_prefix<Operation, Algorithm><<<blocks, 256, 0, stream>>>(in, out, offsets, n, width, form);
}

template <class Algorithm>
__global__ void reduce_parts(const int* in, int* partial, int n)
{
    int total = 0;
    for (int first = 16 * (blockIdx.x * blockDim.x + threadIdx.x); first < n; first += 16 * blockDim.x * gridDim.x) {
        total += Algorithm{}(in + first, in + asc::std::min(first + 16, n));
    }
    const int sum = asc_reduce_add(total);
    if ((threadIdx.x & 31) == 0)
        partial[(blockIdx.x * blockDim.x + threadIdx.x) / 32] = sum;
}

__global__ void finish_reduce(const int* partial, int count, int init, int* out)
{
    __ubuf__ int warp_sums[8];
    const int lane = threadIdx.x % 32;
    int value = 0;
    for (int i = threadIdx.x; i < count; i += blockDim.x)
        value += partial[i];
    const int sum = asc_reduce_add(value);
    if (lane == 0)
        warp_sums[threadIdx.x / 32] = sum;
    asc_syncthreads();
    if (threadIdx.x < 32) {
        const int block_sum = asc_reduce_add(lane < 8 ? warp_sums[lane] : 0);
        if (lane == 0)
            *out = block_sum + init;
    }
}

template <Op Operation, class Algorithm>
void launch_reduce(const int* in, int* out, int* partial, int n, void* stream)
{
    const int needed = (n + 4095) / 4096;
    const int blocks = needed < 128 ? needed : 128;
    reduce_parts<Algorithm><<<blocks, 256, 0, stream>>>(in, partial, n);
    finish_reduce<<<1, 256, 0, stream>>>(partial, blocks * 8, Operation == Op::reduce ? 0 : 42, out);
}
}  // namespace numeric_bench
