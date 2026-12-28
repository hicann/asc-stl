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
#include "selection_prefix.hpp"
#include <asc/std/functional>
#include <asc/std/iterator>

namespace compact {
struct Below {
    int cutoff;
    asc_stl_lib_api bool operator()(int x) const
    {
        return x < cutoff;
    }
};
struct Even {
    asc_stl_lib_api bool operator()(int x) const
    {
        return (x & 1) == 0;
    }
};

template <class Op>
__global__ void count_kernel(const int* input, unsigned* offsets, unsigned n, unsigned span, int threshold)
{
    unsigned id = blockIdx.x * blockDim.x + threadIdx.x, first = id * span;
    if (first >= n)
        return;
    unsigned last = asc::std::min(n, first + span);
    unsigned kept = 0;
    for (unsigned i = first; i < last; ++i)
        kept += Op::keep(input, i, threshold);
    offsets[id] = kept;
}

template <class Op>
__global__ void scatter_kernel(int* input, int* output, const unsigned* offsets, unsigned n, unsigned span,
    unsigned partitions, int threshold, bool custom)
{
    const unsigned id = blockIdx.x * blockDim.x + threadIdx.x, first = id * span;
    if (first >= n)
        return;
    const unsigned last = asc::std::min(n, first + span);
    Op::scatter(input, output, first, last, offsets[id], offsets[id + 1], offsets[partitions], n, threshold, custom);
}

template <bool Full>
__global__ void restore_kernel(const int* output, int* input, const unsigned* offsets, unsigned parts, unsigned n)
{
    unsigned limit = Full ? n : offsets[parts];
    for (unsigned i = (blockIdx.x * blockDim.x + threadIdx.x) * 4; i < limit; i += gridDim.x * blockDim.x * 4)
        asc::std::copy_n(output + i, asc::std::min(4u, limit - i), input + i);
}

template <class Op>
void submit(int* input, int* output, unsigned* offsets, unsigned n, unsigned span, unsigned parts, int th, bool custom,
    void* stream)
{
    unsigned blocks = (parts + 255) / 256;
    count_kernel<Op><<<blocks, 256, 0, stream>>>(input, offsets, n, span, th);
    selection::exclusive_offsets<<<1, 256, 0, stream>>>(offsets, parts);
    scatter_kernel<Op><<<blocks, 256, 0, stream>>>(input, output, offsets, n, span, parts, th, custom);
    if constexpr (Op::inplace)
        restore_kernel<Op::full><<<blocks, 256, 0, stream>>>(output, input, offsets, parts, n);
}
}  // namespace compact
