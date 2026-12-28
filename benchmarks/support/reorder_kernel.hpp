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
#include <asc/std/iterator>

namespace reorder_device {
constexpr unsigned threads = 256, tile = 4;
inline unsigned blocks_for(unsigned count)
{
    unsigned needed = 1 + (count - 1) / threads;
    return needed < 128 ? needed : 128;
}
struct Equals42 {
    asc_stl_lib_api bool operator()(int value) const
    {
        return value == 42;
    }
};

template <class Action>
__global__ void ranged_kernel(int* in, int* out, unsigned n, bool alternate)
{
    for (unsigned first = (blockIdx.x * blockDim.x + threadIdx.x) * tile; first < n;
         first += gridDim.x * blockDim.x * tile)
        Action{}(in, out, first, asc::std::min(n, first + tile), n, alternate);
}

template <class Action>
void ranged(int* in, int* out, unsigned n, bool alternate, void* stream)
{
    ranged_kernel<Action><<<blocks_for(1 + (n - 1) / tile), threads, 0, stream>>>(in, out, n, alternate);
}

// Bidirectional logical chain. The end is an integer position, so constructing it
// never forms an out-of-bounds pointer for the final non-contiguous element.
struct Strided {
    using iterator_category = asc::std::bidirectional_iterator_tag;
    using difference_type = int;
    using value_type = int;
    using reference = int&;
    using pointer = int*;
    int* base;
    unsigned stride, position;
    asc_stl_lib_api int& operator*() const
    {
        return base[position * stride];
    }
    asc_stl_lib_api Strided& operator++()
    {
        ++position;
        return *this;
    }
    asc_stl_lib_api Strided& operator--()
    {
        --position;
        return *this;
    }
    asc_stl_lib_api Strided operator++(int)
    {
        Strided old = *this;
        ++*this;
        return old;
    }
    asc_stl_lib_api Strided operator--(int)
    {
        Strided old = *this;
        --*this;
        return old;
    }
    asc_stl_lib_api bool operator==(Strided other) const
    {
        return position == other.position && base == other.base && stride == other.stride;
    }
    asc_stl_lib_api bool operator!=(Strided other) const
    {
        return !(*this == other);
    }
};
}  // namespace reorder_device
