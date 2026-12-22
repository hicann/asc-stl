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

#include "search_types.hpp"
#include <asc/std/algorithm>
#include <asc/std/functional>
#include <simt_api/device_atomic_functions.h>
#include <simt_api/device_warp_functions.h>

namespace search_bench {

template <Operation Op, class Search>
__global__ void search_kernel(const int* data, int n, bool alternate, int* output)
{
    constexpr int chunk = 16;
    const int lane = blockIdx.x * blockDim.x + threadIdx.x;
    const int stride = gridDim.x * blockDim.x * chunk;
    const int identity = returns_index<Op> ? n : static_cast<int>(Op != Operation::any);
    int selected = identity;
    for (int first = lane * chunk; first < n; first += stride) {
        const int last = asc::std::min(first + chunk, n);
        selected = Search{}(data, first, last, n, alternate);
        if (selected != identity) break;
    }
    // All lanes participate, including lanes whose chunk lies beyond the tail.
    if constexpr (Op == Operation::any) {
        const int warp_result = asc_reduce_max(selected);
        if ((threadIdx.x & 31) == 0) asc_atomic_max(output, warp_result);
    } else {
        const int warp_result = asc_reduce_min(selected);
        if ((threadIdx.x & 31) == 0) asc_atomic_min(output, warp_result);
    }
}

template <Operation Op, class Search>
void launch(const int* data, int n, bool alternate, int* out, void* stream)
{
    constexpr int threads = 256;
    const int needed = (n + threads * 16 - 1) / (threads * 16);
    const int blocks = needed < 128 ? needed : 128;
    search_kernel<Op, Search><<<blocks, threads, 0, stream>>>(data, n, alternate, out);
}
}  // namespace search_bench
