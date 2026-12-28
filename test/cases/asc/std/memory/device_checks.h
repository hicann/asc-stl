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

#ifndef asc_stl_lib_guard_test_cases_asc_std_memory_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_memory_device_checks_h

#include <asc/std/memory>
#include <asc/std/new>
#include "../../../../support/vocabulary_copy_test.h"

namespace asc_stl_test_memory {

template <class T>
struct propagating_allocator {
    using value_type = T;
    using size_type = unsigned short;
    using difference_type = short;
    using is_always_equal = asc::std::true_type;
    using propagate_on_container_copy_assignment = asc::std::true_type;
    using propagate_on_container_move_assignment = asc::std::true_type;
    using propagate_on_container_swap = asc::std::true_type;
};

struct custom_pointer {
    using element_type = int;
    using difference_type = short;
};

struct fixed_allocator {
    using value_type = asc_stl_copy_test::payload;
    using size_type = asc::std::size_t;
    value_type* storage;
    unsigned allocations;
    unsigned deallocations;
    bool selected = false;

    asc_stl_lib_api value_type* allocate(size_type count)
    {
        if (count != 1)
            return nullptr;
        ++allocations;
        return storage;
    }
    asc_stl_lib_api void deallocate(value_type* pointer, size_type count) noexcept
    {
        if (pointer == storage && count == 1)
            ++deallocations;
    }
    asc_stl_lib_api size_type max_size() const noexcept
    {
        return 1;
    }
    asc_stl_lib_api fixed_allocator select_on_container_copy_construction() const noexcept
    {
        return {storage, 0, 0, true};
    }
};

asc_stl_lib_api int allocator_contract(int seed)
{
    namespace s = asc::std;
    using payload = asc_stl_copy_test::payload;
    using traits = s::allocator_traits<fixed_allocator>;
    using marked = s::allocator_traits<propagating_allocator<int>>;
    using ptr = s::pointer_traits<custom_pointer>;
    static_assert(s::is_same_v<decltype(s::allocator_arg), const s::allocator_arg_t>);
    static_assert(s::is_empty_v<s::allocator_arg_t> && !s::is_constructible_v<s::allocator_arg_t, int>);
    static_assert(s::is_nothrow_default_constructible_v<s::allocator_arg_t>);
    static_assert(s::is_trivially_destructible_v<s::allocator_arg_t>);
    static_assert(s::is_same_v<marked::allocator_type, propagating_allocator<int>>);
    static_assert(s::is_same_v<traits::const_pointer, const payload*>);
    static_assert(s::is_same_v<traits::const_void_pointer, const void*>);
    static_assert(
        s::is_same_v<marked::difference_type, short> && s::is_same_v<traits::difference_type, __PTRDIFF_TYPE__>);
    static_assert(marked::is_always_equal::value && !traits::is_always_equal::value);
    static_assert(s::is_same_v<traits::pointer, payload*>);
    static_assert(marked::propagate_on_container_copy_assignment::value &&
        !traits::propagate_on_container_copy_assignment::value);
    static_assert(marked::propagate_on_container_move_assignment::value &&
        !traits::propagate_on_container_move_assignment::value);
    static_assert(marked::propagate_on_container_swap::value && !traits::propagate_on_container_swap::value);
    static_assert(s::is_same_v<marked::rebind_alloc<long>, propagating_allocator<long>>);
    static_assert(s::is_same_v<marked::rebind_traits<long>, s::allocator_traits<propagating_allocator<long>>>);
    static_assert(s::is_same_v<marked::size_type, unsigned short> && s::is_same_v<traits::size_type, s::size_t>);
    static_assert(s::is_same_v<marked::value_type, int> && s::is_same_v<traits::value_type, payload>);
    static_assert(s::is_same_v<traits::void_pointer, void*>);
    static_assert(s::is_same_v<ptr::difference_type, short> &&
        s::is_same_v<s::pointer_traits<int*>::difference_type, __PTRDIFF_TYPE__>);
    static_assert(
        s::is_same_v<ptr::pointer, custom_pointer> && s::is_same_v<s::pointer_traits<const int*>::pointer, const int*>);
    alignas(16) unsigned char raw[sizeof(payload)];
    auto* storage = reinterpret_cast<payload*>(raw);
    fixed_allocator allocator{storage, 0, 0, false};
    if (traits::max_size(allocator) != 1 || !traits::select_on_container_copy_construction(allocator).selected ||
        allocator.selected || s::assume_aligned<16>(raw) != raw || s::to_address(storage) != storage)
        return 13;
    if (traits::allocate(allocator, 2) != nullptr || allocator.allocations != 0)
        return 16;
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

struct misleading_address {
    int value;
    asc_stl_lib_api misleading_address* operator&() noexcept  // NOLINT(runtime/operator)
    {
        return nullptr;
    }
};
struct allocator_aware {
    using allocator_type = fixed_allocator;
};
static_assert(asc::std::uses_allocator<allocator_aware, fixed_allocator>::value);
static_assert(!asc::std::uses_allocator<allocator_aware, int>::value);
static_assert(
    asc::std::uses_allocator_v<allocator_aware, fixed_allocator> && !asc::std::uses_allocator_v<int, fixed_allocator>);

asc_stl_lib_api int pointer_contract(int seed)
{
    namespace s = asc::std;
    using traits = s::pointer_traits<misleading_address*>;
    static_assert(s::is_same_v<traits::element_type, misleading_address>);
    static_assert(s::is_same_v<traits::rebind<const int>, const int*>);
    misleading_address object{seed};
    auto* actual = s::addressof(object);
    if (&object != nullptr || actual == nullptr || traits::pointer_to(object) != actual ||
        s::to_address(actual) != actual || s::to_address(static_cast<int*>(nullptr)) != nullptr)
        return 17;
    s::allocation_result<int*> empty{nullptr, 0};
    s::allocation_result<int*, unsigned short> one{&object.value, 1};
    if (empty.ptr != nullptr || empty.count != 0 || one.ptr != &object.value || one.count != 1)
        return 18;
    alignas(16) unsigned char storage[sizeof(int) + 1];
    if (!s::is_sufficiently_aligned<16>(storage) || s::is_sufficiently_aligned<16>(storage + 1))
        return 19;
    auto* original = s::construct_at(reinterpret_cast<int*>(storage), -1);
    s::destroy_at(original);
    auto* replacement = s::construct_at(reinterpret_cast<int*>(storage), seed);
    auto* current = s::launder(original);
    const bool replaced = current == replacement && *current == seed;
    s::destroy_at(replacement);
    return replaced ? 0 : 20;
}

asc_stl_lib_api int empty_ranges(int seed)
{
    namespace s = asc::std;
    int src = seed, sentinel = -17;
    int* dst = &sentinel;
    if (s::uninitialized_copy(&src, &src, dst) != dst || s::uninitialized_move(&src, &src, dst) != dst)
        return 21;
    s::uninitialized_fill(dst, dst, seed);
    s::uninitialized_default_construct(dst, dst);
    s::uninitialized_value_construct(dst, dst);
    s::destroy(dst, dst);
    for (int count = -1; count <= 0; ++count) {
        if (s::uninitialized_copy_n(&src, count, dst) != dst || s::uninitialized_fill_n(dst, count, seed) != dst ||
            s::uninitialized_default_construct_n(dst, count) != dst ||
            s::uninitialized_value_construct_n(dst, count) != dst || s::destroy_n(dst, count) != dst)
            return 22;
        auto moved = s::uninitialized_move_n(&src, count, dst);
        if (moved.first != &src || moved.second != dst)
            return 23;
    }
    return sentinel == -17 && src == seed ? 0 : 24;
}

asc_stl_lib_api int check_alignment_offsets()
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
    return 0;
}

template <class DstType, class SrcType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_copy_and_fill(DstType& dst, SrcType& src)
{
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
    return 0;
}

template <class DstType, class SrcType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_default_construction(DstType& dst, SrcType& src)
{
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
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (const int failure = check_alignment_offsets())
        return failure;
    alignas(int) unsigned char raw[3 * sizeof(int)];
    auto* dst = reinterpret_cast<int*>(raw);
    int src[] = {3, -1, seed};
    if (const int failure = check_copy_and_fill(dst, src))
        return failure;
    if (const int failure = check_default_construction(dst, src))
        return failure;
    auto last = asc::std::uninitialized_move_n(src, 3, dst);
    if (last.first != src + 3 || last.second != dst + 3 || dst[2] != seed)
        return 11;
    asc::std::destroy(dst, dst + 3);
    if (asc::std::construct_at(dst, 11) != dst || *asc::std::addressof(*dst) != 11)
        return 12;
    asc::std::destroy_at(dst);
    if (int result = pointer_contract(seed))
        return result;
    if (int result = empty_ranges(seed))
        return result;
    return allocator_contract(seed);
}
}  // namespace asc_stl_test_memory

#endif  // asc_stl_lib_guard_test_cases_asc_std_memory_device_checks_h
