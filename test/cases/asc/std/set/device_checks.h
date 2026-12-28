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

#ifndef asc_stl_lib_guard_test_cases_asc_std_set_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_set_device_checks_h

#include <asc/std/set>
#include <asc/std/type_traits>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_set {
struct ascending {
    asc_stl_lib_host_simt_api bool operator()(int a, int b) const
    {
        return a < b;
    }
};

template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_set_insertion(AType& a, int seed)
{
    using value = typename AType::value_type;
    if (!a.empty() || a.begin() != a.end() || a.count(9) || a.find(9) != a.end())
        return 1;
    for (int n = 0; n < 19; ++n) {
        const int k = (seed * n) % 19;
        const value input = k;
        auto inserted = a.insert(input);
        auto duplicate = a.insert(static_cast<int>(k));
        if (!inserted.second || duplicate.second || inserted.first != duplicate.first || a.count(k) != 1)
            return 2;
        if (*inserted.first != k || *duplicate.first != k || a.find(k) != inserted.first)
            return 3;
    }
    return 0;
}

template <class AType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_ordered_values(AType& a)
{
    unsigned visited = 0;
    unsigned members = 0;
    for (auto it = a.begin(); it != a.end(); ++it) {
        const int key = *it;
        if (key != static_cast<int>(visited))
            return 5;
        if (key < 0 || key >= 19 || (members & (1u << key)))
            return 6;
        members |= 1u << key;
        ++visited;
    }
    return visited == a.size() && members == (1u << 19) - 1 && a.find(23) == a.end() ? 0 : 7;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::set<int, ascending, allocator>;
    static_assert(asc::std::is_same_v<typename table::size_type, __SIZE_TYPE__>);
    using value = typename table::value_type;
    using iter = typename table::iterator;
    static_assert(asc::std::is_same_v<value, int>);
    static_assert(!asc::std::is_assignable_v<decltype(*asc::std::declval<iter&>()), value>);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{ascending{}, allocator(&state)};
        if (const int failure = check_set_insertion(a, seed))
            return failure;
        if (const int failure = check_ordered_values(a))
            return failure;
        table moved(static_cast<table&&>(a));
        table target{allocator(&state)};
        target.insert(-1);
        target = static_cast<table&&>(moved);
        if (!a.empty() || !moved.empty() || target.size() != 19 || target.count(-1) != 0)
            return 8;
        target.clear();
        if (!target.empty() || target.begin() != target.end() || target.find(7) != target.end())
            return 11;
        const int freed = state.deallocations;
        target.clear();
        if (state.deallocations != freed || target.size() != 0)
            return 13;
        const auto only = target.insert(-seed);
        if (!only.second || target.size() != 1 || target.find(-seed) != target.begin() || target.count(seed + 1) != 0)
            return 14;
        auto it = target.begin();
        if (*it != -seed || ++it != target.end())
            return 15;
    }
    return state.allocations == state.deallocations ? 0 : 12;
}
}  // namespace asc_stl_test_set

#endif  // asc_stl_lib_guard_test_cases_asc_std_set_device_checks_h
