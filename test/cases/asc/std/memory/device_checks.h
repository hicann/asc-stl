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

#ifndef ASC_STL_TEST_MEMORY_DEVICE_CHECKS_H
#define ASC_STL_TEST_MEMORY_DEVICE_CHECKS_H

#include <asc/std/memory>
#include "../../../../support/vocabulary_copy_test.h"

namespace asc_stl_test_memory {

struct fixed_allocator {
    using value_type = asc_stl_copy_test::payload;
    using size_type = asc::std::size_t;
    value_type* storage;
    unsigned allocations;
    unsigned deallocations;
    bool selected = false;

    CANN_ASC_STL_API value_type* allocate(size_type count)
    {
        if (count != 1)
            return nullptr;
        ++allocations;
        return storage;
    }
    CANN_ASC_STL_API void deallocate(value_type* pointer, size_type count) noexcept
    {
        if (pointer == storage && count == 1)
            ++deallocations;
    }
    CANN_ASC_STL_API size_type max_size() const noexcept
    {
        return 1;
    }
    CANN_ASC_STL_API fixed_allocator select_on_container_copy_construction() const noexcept
    {
        return {storage, 0, 0, true};
    }
};

CANN_ASC_STL_API int allocator_contract(int seed)
{
    namespace s = asc::std;
    using payload = asc_stl_copy_test::payload;
    using traits = s::allocator_traits<fixed_allocator>;
    alignas(16) unsigned char raw[sizeof(payload)];
    auto* storage = reinterpret_cast<payload*>(raw);
    fixed_allocator allocator{storage, 0, 0, false};
    if (traits::max_size(allocator) != 1 || !traits::select_on_container_copy_construction(allocator).selected ||
        allocator.selected || s::assume_aligned<16>(raw) != raw || s::to_address(storage) != storage)
        return 13;
    auto* value = traits::allocate(allocator, 1);
    if (value != storage || allocator.allocations != 1)
        return 14;
    asc_stl_copy_test::counts count;
    traits::construct(allocator, value, count, seed);
    const bool alive = count.live == 1 && value->value == seed;
    traits::destroy(allocator, value);
    traits::deallocate(allocator, value, 1);
    return alive && count.live == 0 && allocator.deallocations == 1 ? 0 : 15;
}

CANN_ASC_STL_API int check(int seed = 7)
{
    alignas(16) unsigned char storage[32]{};
    for (unsigned offset = 0; offset < 8; ++offset) {
        for (unsigned length = 0; length <= 16; ++length) {
            void* p = storage + offset;
            asc::std::size_t space = length;
            const unsigned padding = (8 - offset) % 8;
            void* result = asc::std::align(8, 4, p, space);
            if (length < padding + 4) {
                if (result || p != storage + offset || space != length)
                    return 1;
            } else if (result != storage + offset + padding || p != result || space != length - padding) {
                return 2;
            }
        }
    }
    alignas(int) unsigned char raw[3 * sizeof(int)];
    auto* dst = reinterpret_cast<int*>(raw);
    int src[] = {3, -1, seed};
    if (asc::std::uninitialized_copy(src, src + 3, dst) != dst + 3 || dst[1] != -1)
        return 3;
    if (asc::std::destroy_n(dst, 3) != dst + 3 || asc::std::uninitialized_copy_n(src, -2, dst) != dst)
        return 4;
    asc::std::uninitialized_fill(dst, dst + 3, 9);
    if (dst[0] != 9 || dst[2] != 9)
        return 5;
    asc::std::destroy(dst, dst + 3);
    if (asc::std::uninitialized_fill_n(dst, 3, 13) != dst + 3 || dst[1] != 13)
        return 6;
    asc::std::destroy(dst, dst + 3);
    asc::std::uninitialized_default_construct(dst, dst + 3);
    asc::std::destroy(dst, dst + 3);
    if (asc::std::uninitialized_default_construct_n(dst, 3) != dst + 3)
        return 7;
    asc::std::destroy(dst, dst + 3);
    asc::std::uninitialized_value_construct(dst, dst + 3);
    if (dst[0] || dst[1] || dst[2])
        return 8;
    asc::std::destroy(dst, dst + 3);
    if (asc::std::uninitialized_value_construct_n(dst, 3) != dst + 3 || dst[0] || dst[2])
        return 9;
    asc::std::destroy(dst, dst + 3);
    if (asc::std::uninitialized_move(src, src + 3, dst) != dst + 3 || dst[1] != -1)
        return 10;
    asc::std::destroy(dst, dst + 3);
    auto last = asc::std::uninitialized_move_n(src, 3, dst);
    if (last.first != src + 3 || last.second != dst + 3 || dst[2] != 7)
        return 11;
    asc::std::destroy(dst, dst + 3);
    if (asc::std::construct_at(dst, 11) != dst || *asc::std::addressof(*dst) != 11)
        return 12;
    asc::std::destroy_at(dst);
    return allocator_contract(seed);
}
}  // namespace asc_stl_test_memory

#endif  // ASC_STL_TEST_MEMORY_DEVICE_CHECKS_H
