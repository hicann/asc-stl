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

#ifndef asc_stl_lib_guard_test_cases_asc_std_forward_list_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_forward_list_device_checks_h

#include <asc/std/forward_list>
#include <asc/std/type_traits>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_forward_list {
struct overloaded_address {
    int value;
    asc_stl_lib_host_simt_api explicit overloaded_address(int n) noexcept : value(n)
    {}
    asc_stl_lib_host_simt_api overloaded_address* operator&() noexcept  // NOLINT(runtime/operator)
    {
        return nullptr;
    }
};

template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_front_insertion(AType& a, int first)
{
    a.push_front(first);
    a.push_front(2);
    const auto& c = a;
    int& front = a.emplace_front(1);
    if (&front != &c.front() || c.front() != 1)
        return 2;
    auto it = a.begin();
    if (*it.operator->() != 1 || *it++ != 1 || *++it != 3 || ++it != a.end())
        return 3;
    a.pop_front();
    return 0;
}

template <class AType, class MovedType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_moved_sequence(AType& a, MovedType& moved, int seed)
{
    if (!moved.empty() || a.front() != 2)
        return 4;
    a.clear();
    if (!a.empty() || a.begin() != a.end())
        return 6;
    a.clear();
    a.push_front(-seed);
    auto single = a.begin();
    if (a.empty() || *single != -seed || ++single != a.end())
        return 8;
    a.pop_front();
    if (!a.empty() || a.begin() != a.end())
        return 9;
    return 0;
}

template <class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_overloaded_address(StateType& state, int seed)
{
    {
        using address_allocator = asc_stl_test::inline_arena_allocator<overloaded_address>;
        asc::std::forward_list<overloaded_address, address_allocator> values{address_allocator(&state)};
        values.emplace_front(seed);
        auto ptr = values.begin().operator->();
        if (!ptr || ptr->value != seed)
            return 13;
    }
    return 0;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::forward_list<int, allocator>;
    namespace s = asc::std;
    static_assert(s::is_same_v<table::allocator_type, allocator>);
    static_assert(s::is_same_v<table::value_type, int> && !s::is_const_v<table::value_type>);
    static_assert(s::is_same_v<table::reference, int&> && s::is_assignable_v<table::reference, int>);
    static_assert(s::is_same_v<table::const_reference, const int&> && !s::is_assignable_v<table::const_reference, int>);
    static_assert(s::is_same_v<table::size_type, __SIZE_TYPE__> && s::is_unsigned_v<table::size_type>);
    static_assert(s::is_same_v<table::iterator::iterator_category, s::forward_iterator_tag>);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        if (!a.empty() || a.begin() != a.end())
            return 1;
        const int first = seed - 4;
        if (const int failure = check_front_insertion(a, first))
            return failure;
        table moved(static_cast<table&&>(a));
        a = static_cast<table&&>(moved);
        if (const int failure = check_moved_sequence(a, moved, seed))
            return failure;
        table vacant{allocator(&state)};
        a.emplace_front(first);
        const int released = state.deallocations;
        if (&(a = static_cast<table&&>(vacant)) != &a || !a.empty() || state.deallocations != released + 1 ||
            !vacant.empty())
            return 10;
        int& new_front = a.emplace_front(-seed);
        if (&new_front != &a.front() || a.front() != -seed)
            return 11;
        auto& alias = a;
        a = static_cast<table&&>(alias);
        if (a.empty() || a.front() != -seed)
            return 12;
    }
    if (const int failure = check_overloaded_address(state, seed))
        return failure;
    return state.allocations == state.deallocations ? 0 : 7;
}
}  // namespace asc_stl_test_forward_list

#endif  // asc_stl_lib_guard_test_cases_asc_std_forward_list_device_checks_h
