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

#ifndef asc_stl_lib_guard_test_cases_asc_std_list_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_list_device_checks_h

#include <asc/std/list>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_list {
struct element {
    element* operator&() = delete;  // NOLINT(runtime/operator)
};

template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_bidirectional_insertion(AType& a, int seed)
{
    if (!a.empty() || a.begin() != a.end())
        return 1;
    const int first = seed - 6;
    a.push_back(first);
    a.push_back(2);
    a.push_front(first);
    a.push_front(0);
    const auto& c = a;
    if (&a.emplace_back(3) != &a.back() || &a.emplace_front(-1) != &a.front() || c.front() != -1 || c.back() != 3 ||
        c.size() != 6)
        return 2;
    auto it = a.end();
    if (*--it != 3 || *--it != 2 || *it++ != 2 || *it != 3)
        return 3;
    return 0;
}

template <class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_single_node_release(StateType& state, int seed)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::list<int, allocator>;
    const int before = state.deallocations;
    {
        table one{allocator(&state)};
        int& entry = one.emplace_front(seed);
        const table& view = one;
        if (one.size() != 1 || &entry != &view.front() || &entry != &view.back() || &*one.begin() != &entry ||
            &*--one.end() != &entry)
            return 8;
        one.pop_back();
        if (!one.empty() || one.begin() != one.end() || state.deallocations != before + 1)
            return 9;
        one.emplace_back(seed + 1);
        one.pop_front();
        one.clear();
        if (!one.empty() || state.deallocations != before + 2)
            return 10;
        one.emplace_back(seed);
    }
    return state.deallocations == before + 3 && state.allocations == state.deallocations ? 0 : 11;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::list<int, allocator>;
    static_assert(asc::std::is_same_v<typename table::reference, int&>);
    static_assert(asc::std::is_same_v<typename table::size_type, __SIZE_TYPE__>);
    static_assert(
        asc::std::is_same_v<typename table::value_type, int> && !asc::std::is_reference_v<typename table::value_type>);
    static_assert(asc::std::is_same_v<typename table::allocator_type, allocator>);
    static_assert(asc::std::is_same_v<typename table::const_reference, const int&> &&
        !asc::std::is_assignable_v<typename table::const_reference, int>);
    static_assert(asc::std::is_same_v<decltype(*asc::std::declval<typename table::iterator&>()), int&>);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        if (const int failure = check_bidirectional_insertion(a, seed))
            return failure;
        a.pop_front();
        a.pop_back();
        auto it = a.end();
        --it;
        if (*it-- != 2 || *it.operator->() != 1)
            return 4;
        auto survivor = it;
        table moved(static_cast<table&&>(a));
        a.push_back(seed);
        ++survivor;
        if (++survivor != moved.end() || *--survivor != 2)
            return 12;
        a = static_cast<table&&>(moved);
        if (++survivor != a.end() || *--survivor != 2)
            return 13;
        if (!moved.empty() || a.size() != 4 || a.front() != 0 || a.back() != 2)
            return 5;
        a.clear();
        if (!a.empty() || a.begin() != a.end())
            return 6;
    }
    if (state.allocations != state.deallocations)
        return 7;
    {
        using alloc = asc_stl_test::inline_arena_allocator<element>;
        asc::std::list<element, alloc> elements{alloc(&state)};
        auto& item = elements.emplace_back();
        if (elements.begin().operator->() != asc::std::addressof(item))
            return 14;
    }
    return check_single_node_release(state, seed);
}
}  // namespace asc_stl_test_list

#endif  // asc_stl_lib_guard_test_cases_asc_std_list_device_checks_h
