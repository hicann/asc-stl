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

#include <asc/std/algorithm>
#include <asc/std/functional>
#include <simt_api/device_warp_functions.h>

namespace scalar_bench {
// A partial is either an element count or the index of the first local minimum.
template <bool Minimum, bool Highest = false>
asc_stl_lib_api int combine(const int* in, int n, int a, int b)
{
    if constexpr (Minimum) {
        if (a == n)
            return b;
        if (b == n)
            return a;
        if (in[a] == in[b])
            return asc::std::min(a, b);
        return (Highest ? in[a] > in[b] : in[a] < in[b]) ? a : b;
    } else
        return a + b;
}

template <bool Minimum, bool Highest = false>
asc_stl_lib_api int warp_result(const int* in, int n, int value)
{
    if constexpr (Minimum) {
        const int mine = value == n ? (Highest ? (-2147483647 - 1) : 2147483647) : in[value];
        const int best = Highest ? asc_reduce_max(mine) : asc_reduce_min(mine);
        return asc_reduce_min(mine == best ? value : n);
    } else
        return asc_reduce_add(value);
}

template <bool Minimum, class Algorithm, bool Highest = false>
__global__ void scalar_partials(const int* in, int n, bool alternate, int* partial)
{
    constexpr int chunk = 16;
    const int tid = blockDim.x * blockIdx.x + threadIdx.x;
    int local = Minimum ? n : 0;
    for (int i = tid * chunk; i < n; i += gridDim.x * blockDim.x * chunk) {
        const int end = asc::std::min(i + chunk, n);
        local = combine<Minimum, Highest>(in, n, local, Algorithm{}(in, i, end, alternate));
    }
    const int value = warp_result<Minimum, Highest>(in, n, local);
    if ((threadIdx.x & 31) == 0)
        partial[tid / 32] = value;
}

template <bool Minimum, bool Highest = false>
__global__ void scalar_finish(const int* in, int n, const int* partial, int count, int* result)
{
    int local = Minimum ? n : 0;
    for (int i = threadIdx.x; i < count; i += 32)
        local = combine<Minimum, Highest>(in, n, local, partial[i]);
    const int value = warp_result<Minimum, Highest>(in, n, local);
    if (threadIdx.x == 0)
        *result = value;
}

template <bool Minimum, class Algorithm, bool Highest = false>
void launch_scalar(const int* in, int n, bool alternate, int* partial, int* out, void* stream)
{
    const int needed = 1 + (n - 1) / (256 * 16);
    const int blocks = needed < 128 ? needed : 128;
    scalar_partials<Minimum, Algorithm, Highest><<<blocks, 256, 0, stream>>>(in, n, alternate, partial);
    scalar_finish<Minimum, Highest><<<1, 32, 0, stream>>>(in, n, partial, blocks * 8, out);
}
}  // namespace scalar_bench
