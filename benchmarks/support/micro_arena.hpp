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
#include <asc/std/new>
namespace micro {
struct alignas(64) Arena {
    unsigned used;
    unsigned allocations;
    alignas(64) unsigned char pool[2048];
};
template <class T>
struct Allocator {
    using value_type = T;
    using pointer = T*;
    using size_type = __SIZE_TYPE__;
    template <class U>
    struct rebind {
        using other = Allocator<U>;
    };
    Arena* state;
    CANN_ASC_STL_HOST_SIMT_API explicit Allocator(Arena* a) : state(a)
    {}
    template <class U>
    CANN_ASC_STL_HOST_SIMT_API Allocator(const Allocator<U>& other) : state(other.state)
    {}
    CANN_ASC_STL_HOST_SIMT_API T* allocate(size_type n)
    {
        unsigned start = (state->used + alignof(T) - 1) & ~unsigned(alignof(T) - 1);
        if (start > sizeof(state->pool) || n > (sizeof(state->pool) - start) / sizeof(T))
            return nullptr;
        state->used = start + unsigned(n * sizeof(T));
        ++state->allocations;
        return reinterpret_cast<T*>(state->pool + start);
    }
    CANN_ASC_STL_HOST_SIMT_API void deallocate(T*, size_type) noexcept
    {}
};
}  // namespace micro
