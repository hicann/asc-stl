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

namespace bench_update {
constexpr unsigned threads = 256, items = 4, max_blocks = 128;

// Operation owns just the standard-library call. Tiling is shared by all five map-style updates.
template <class Operation>
__global__ void update_kernel(int* output, unsigned n)
{
    const unsigned lane = blockIdx.x * blockDim.x + threadIdx.x;
    for (unsigned first = lane * items; first < n; first += gridDim.x * blockDim.x * items) {
        const unsigned count = asc::std::min(items, n - first);
        Operation{}(output + first, count);
    }
}

template <class Operation>
void submit(int* output, unsigned n, void* stream)
{
    const unsigned needed = 1 + (n - 1) / (threads * items);
    const unsigned blocks = needed < max_blocks ? needed : max_blocks;
    update_kernel<Operation><<<blocks, threads, 0, stream>>>(output, n);
}

struct Square {
    asc_stl_lib_api void operator()(int& x) const
    {
        x = x * x;
    }
};
struct Generate42 {
    asc_stl_lib_api int operator()() const
    {
        return 42;
    }
};
}  // namespace bench_update
