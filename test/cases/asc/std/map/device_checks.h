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

#ifndef asc_stl_lib_guard_test_cases_asc_std_map_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_map_device_checks_h

#include <asc/std/map>
#include <asc/std/type_traits>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_map {
struct ascending {
    asc_stl_lib_host_simt_api bool operator()(int a, int b) const
    {
        return a < b;
    }
};

struct immovable {
    int value = 11;
    asc_stl_lib_host_simt_api immovable() noexcept = default;
    immovable(const immovable&) = delete;
    immovable(immovable&&) = delete;
};

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_immovable_mapped_value(void* workspace, int seed)
{
    {
        auto& arena = asc_stl_test::start_inline_arena(workspace);
        using alloc = asc_stl_test::inline_arena_allocator<asc::std::__arena_pair<const int, immovable>>;
        asc::std::map<int, immovable, ascending, alloc> fresh{ascending{}, alloc(&arena)};
        if (fresh[seed].value != 11)
            return 71;
        fresh[seed].value = 42;
        if (fresh.size() != 1 || fresh[seed].value != 42)
            return 72;
    }
    return 0;
}

using allocator = asc_stl_test::inline_arena_allocator<asc::std::__arena_pair<const int, int>>;
using table = asc::std::map<int, int, ascending, allocator>;  // NOLINT(build/include_what_you_use)
using value = typename table::value_type;

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_map_insertion(table& a, int seed)
{
    if (!a.empty() || a.begin() != a.end() || a.count(9) || a.find(9) != a.end())
        return 1;
    for (int n = 0; n < 19; ++n) {
        const int k = (seed * n) % 19;
        const value input = value{k, -k};
        auto inserted = a.insert(input);
        auto duplicate = a.insert(value(k, k + 100));
        if (!inserted.second || duplicate.second || inserted.first != duplicate.first || a.count(k) != 1)
            return 2;
        if (inserted.first->first != k || duplicate.first->second != -k || a[k] != -k)
            return 3;
    }
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_ordered_keys(table& a)
{
    unsigned visited = 0;
    unsigned members = 0;
    for (auto it = a.begin(); it != a.end(); ++it) {
        const int key = it->first;
        if (key != static_cast<int>(visited))
            return 5;
        if (key < 0 || key >= 19 || (members & (1u << key)))
            return 6;
        members |= 1u << key;
        ++visited;
    }
    if (visited != a.size() || members != (1u << 19) - 1 || a.find(23) != a.end())
        return 7;
    return 0;
}

template <class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_singleton_map(StateType& state, int seed)
{
    {
        table singleton{allocator(&state)};
        int& mapped = singleton[-seed];
        if (mapped != 0)
            return 13;
        mapped = seed + 1;
        auto original = singleton.find(-seed);
        const int allocated = state.allocations;
        auto duplicate = singleton.insert(value{-seed, 99});
        if (original == singleton.end() || duplicate.second || duplicate.first != original ||
            &singleton[-seed] != &mapped || original->second != seed + 1 || state.allocations != allocated)
            return 14;
        auto pos = singleton.begin();
        if (pos++ != original || pos != singleton.end() || singleton.count(seed) != 0 || singleton.find(seed) != pos)
            return 15;
        singleton.clear();
        singleton.clear();
        if (singleton.size() != 0 || singleton.count(-seed) != 0 || singleton.begin() != singleton.end())
            return 16;
    }
    return state.allocations == state.deallocations ? 0 : 17;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    if (const int failure = check_immovable_mapped_value(workspace, seed))
        return failure;
    static_assert(
        asc::std::is_same_v<decltype(value::first), const int> && asc::std::is_same_v<decltype(value::second), int>);
    static_assert(asc::std::is_same_v<table::size_type, __SIZE_TYPE__> && table::size_type(-1) > 0);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{ascending{}, allocator(&state)};
        if (const int failure = check_map_insertion(a, seed))
            return failure;
        if (const int failure = check_ordered_keys(a))
            return failure;
        table moved(static_cast<table&&>(a));
        table target{allocator(&state)};
        target.insert(value(-1, 2));
        target = static_cast<table&&>(moved);
        if (!a.empty() || !moved.empty() || target.size() != 19 || target.count(-1) != 0)
            return 8;
        if (target[31] != 0 || target.size() != 20 || target.count(31) != 1)
            return 10;
        target.clear();
        if (!target.empty() || target.begin() != target.end() || target.find(7) != target.end())
            return 11;
    }
    if (state.allocations != state.deallocations)
        return 12;
    return check_singleton_map(state, seed);
}
}  // namespace asc_stl_test_map

#endif  // asc_stl_lib_guard_test_cases_asc_std_map_device_checks_h
