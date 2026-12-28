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

#ifndef asc_stl_lib_guard_test_cases_asc_std_deque_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_deque_device_checks_h

#include <asc/std/deque>
#include <asc/std/type_traits>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_deque {
template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_double_ended_insertion(AType& a, int first)
{
    a.push_back(first);
    a.push_back(2);
    a.push_front(first);
    a.push_front(0);
    const auto& c = a;
    int& back = a.emplace_back(3);
    if (&back != &a.back())
        return 2;
    int& front = a.emplace_front(-1);
    if (&front != &a.front() || c.front() != -1 || c.back() != 3 || c.size() != 6)
        return 2;
    return 0;
}

template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_tail_positions(AType& a)
{
    auto tail = a.end();
    const auto old_tail = tail--;
    if (old_tail != a.end() || tail != 5 + a.begin() || *tail != 3 || -5 + tail != a.begin())
        return 14;
    auto it = a.end();
    const int last = *--it;
    const int previous = *--it;
    const int before_increment = *it++;
    if (last != 3 || previous != 2 || before_increment != 2 || *it != 3)
        return 3;
    return 0;
}

template <class AType, class CType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_wrapped_storage(
    AType& a, const CType& c, int first, int seed)
{
    for (int i = 0; i < 16; ++i)
        a.push_back(first + i);
    if (a.size() != 16 || a.end() - a.begin() != 16 || c.front() != first || c.back() != first + 15)
        return 8;
    for (int i = 0; i < 16; ++i)
        if (c[i] != first + i || *(a.begin() + i) != c[i])
            return 9;
    a.pop_front();
    int& new_back = a.emplace_back(-seed);
    if (&new_back != &a.back() || a.size() != 16 || a.front() != first + 1 || a.back() != -seed)
        return 10;
    a.pop_back();
    int& new_front = a.emplace_front(-seed);
    if (&new_front != &a.front() || a.front() != -seed || c[15] != first + 15)
        return 11;
    return 0;
}

template <class AType, class CType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_iterator_order(AType& a, const CType& c)
{
    a.pop_front();
    a.pop_back();
    if (a.end() - a.begin() != 4 || a[0] != 0 || c[3] != 2 || !(a.begin() < a.end()) || !(a.end() > a.begin()) ||
        !(a.end() >= a.begin()) || !(a.begin() <= a.begin()) || (a.end() - 1)[-1] != 1 || *(a.begin() + 3) != 2)
        return 4;
    a.clear();
    if (!a.empty() || a.begin() != a.end())
        return 6;
    return 0;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::deque<int, allocator>;
    namespace s = asc::std;
    static_assert(s::is_same_v<table::allocator_type, allocator>);
    static_assert(s::is_same_v<table::value_type, int> && !s::is_const_v<table::value_type>);
    static_assert(s::is_same_v<table::reference, int&> && s::is_assignable_v<table::reference, int>);
    static_assert(s::is_same_v<table::const_reference, const int&> && !s::is_assignable_v<table::const_reference, int>);
    static_assert(s::is_same_v<table::size_type, __SIZE_TYPE__> && s::is_unsigned_v<table::size_type>);
    static_assert(s::is_same_v<table::iterator::iterator_category, s::random_access_iterator_tag>);
    static_assert(s::is_same_v<table::difference_type, __PTRDIFF_TYPE__> && table::difference_type(-1) < 0);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        if (!a.empty() || a.begin() != a.end())
            return 1;
        const int first = seed - 6;
        if (const int failure = check_double_ended_insertion(a, first))
            return failure;
        const auto& c = a;
        if (const int failure = check_tail_positions(a))
            return failure;
        if (const int failure = check_iterator_order(a, c))
            return failure;
        // Fill all four blocks, then reuse the slot freed at each end.
        if (const int failure = check_wrapped_storage(a, c, first, seed))
            return failure;
        a.clear();
        a.clear();
        a.push_front(-seed);
        if (a.size() != 1 || &a.front() != &a.back() || a.front() != -seed)
            return 12;
        a.pop_back();
        if (!a.empty() || a.begin() != a.end())
            return 13;
        a.emplace_back(first);  // Leave the last element for the destructor.
    }
    return state.allocations == state.deallocations ? 0 : 7;
}
}  // namespace asc_stl_test_deque

#endif  // asc_stl_lib_guard_test_cases_asc_std_deque_device_checks_h
