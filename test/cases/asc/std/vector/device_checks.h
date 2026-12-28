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

#ifndef asc_stl_lib_guard_test_cases_asc_std_vector_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_vector_device_checks_h

#include <asc/std/vector>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_vector {
template <class AType, class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_empty_vector(AType& a, StateType& state)
{
    using table = AType;
    if (!a.empty() || a.begin() != a.end())
        return 1;
    const table& initially_empty = a;
    a.reserve(0);
    if (a.size() != 0 || a.capacity() != 0 || a.data() != nullptr || initially_empty.data() != nullptr ||
        initially_empty.begin() != initially_empty.end() || state.allocations != 0)
        return 8;
    return 0;
}

template <class AType, class CType, class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_vector_growth(
    AType& a, const CType& c, StateType& state, int first)
{
    a.reserve(1);
    a.push_back(first);
    a.push_back(9);
    if (&a.emplace_back(a[0]) != &a.back() || a.size() != 3 || a.capacity() < 3 || a.begin() != a.data() ||
        a.end() != a.data() + 3 || a.front() != 7 || c.begin() != c.data() || c.end() != c.data() + 3 ||
        c.front() != 7 || c.back() != 7 || c[1] != 9 || a.get_allocator().state != &state)
        return 2;
    return 0;
}

template <class AType, class CType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_vector_removal(AType& a, const CType& c, int first)
{
    a.pop_back();
    if (a.size() != 2 || a.back() != 9 || c.front() != first)
        return 10;
    a.pop_back();
    if (&a.front() != &a.back() || &c[0] != c.data())
        return 11;
    a.pop_back();
    if (!a.empty())
        return 13;
    return 0;
}

template <class AType, class SavedType, class CapacityType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_vector_clear(
    AType& a, int first, SavedType& saved, CapacityType& capacity)
{
    a.push_back(first);
    a.clear();
    a.clear();
    if (!a.empty() || a.begin() != a.end() || a.data() != saved || a.capacity() != capacity)
        return 6;
    return 0;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::vector<int, allocator>;
    namespace s = asc::std;
    static_assert(s::is_same_v<table::allocator_type, allocator>);
    static_assert(s::is_same_v<table::const_iterator, const int*>);
    static_assert(s::is_same_v<table::const_pointer, const int*>);
    static_assert(s::is_same_v<table::const_reference, const int&>);
    static_assert(s::is_same_v<table::difference_type, __PTRDIFF_TYPE__>);
    static_assert(s::is_same_v<table::iterator, int*>);
    static_assert(s::is_same_v<table::pointer, int*>);
    static_assert(s::is_same_v<table::reference, int&>);
    static_assert(s::is_same_v<table::size_type, __SIZE_TYPE__>);
    static_assert(s::is_same_v<table::value_type, int>);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        if (const int failure = check_empty_vector(a, state))
            return failure;
        const int first = seed;
        const auto& c = a;
        if (const int failure = check_vector_growth(a, c, state, first))
            return failure;
        auto* saved = a.data();
        const auto capacity = a.capacity();
        const auto allocated = state.allocations;
        a.reserve(capacity);
        a.reserve(capacity - 1);
        if (a.data() != saved || a.capacity() != capacity || state.allocations != allocated)
            return 9;
        table moved(static_cast<table&&>(a));
        a = static_cast<table&&>(moved);
        if (!moved.empty() || moved.capacity() != 0 || moved.data() != nullptr || a.data() != saved ||
            a.get_allocator().state != &state || a.size() != 3 || a[2] != 7)
            return 3;
        if (const int failure = check_vector_removal(a, c, first))
            return failure;
        if (const int failure = check_vector_clear(a, first, saved, capacity))
            return failure;
        a.emplace_back(seed + 1);
        if (a.size() != 1 || a.front() != seed + 1 || a.get_allocator().state != &state)
            return 12;
    }
    return state.allocations == state.deallocations ? 0 : 7;
}
}  // namespace asc_stl_test_vector

#endif  // asc_stl_lib_guard_test_cases_asc_std_vector_device_checks_h
