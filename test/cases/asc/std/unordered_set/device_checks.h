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

#ifndef asc_stl_lib_guard_test_cases_asc_std_unordered_set_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_unordered_set_device_checks_h

#include <asc/std/unordered_set>
#include "../../../../support/inline_arena_allocator.h"
#include "../../../../support/unordered_value_checks.h"

namespace asc_stl_test_unordered_set {
struct collide {
    CANN_ASC_STL_HOST_SIMT_API unsigned operator()(int) const
    {
        return 1;
    }
};
struct equal {
    CANN_ASC_STL_HOST_SIMT_API bool operator()(int a, int b) const
    {
        return a == b;
    }
};

template <class Table>
CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_force_inline int check_collisions(Table& a, int seed)
{
    using value = int;
    if (const int failure = asc_stl_test::check_empty_table(a))
        return failure;
    for (int n = 0; n < 19; ++n) {
        const int k = (seed * n) % 19;
        const value input = k;
        auto inserted = a.insert(input);
        auto duplicate = a.insert(static_cast<int>(k));
        if (!inserted.second || duplicate.second || inserted.first != duplicate.first || a.count(k) != 1)
            return 2;
        if (*inserted.first != k || *duplicate.first != k)
            return 3;
    }
    return asc_stl_test::check_table_members(a, [](auto& it) { return *it; });
}

CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_no_inline int check_values(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::unordered_set<int, collide, equal, allocator>;
    static_assert(asc::std::is_same_v<table::size_type, __SIZE_TYPE__> && table::size_type(-1) > 0);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        if (const int failure = check_collisions(a, seed))
            return failure;
        auto found = a.find(seed);
        if (found == a.end() || *found != seed)
            return 14;
        table moved(static_cast<table&&>(a));
        table target{allocator(&state)};
        target.insert(-1);
        target = static_cast<table&&>(moved);
        if (!a.empty() || !moved.empty() || target.size() != 19 || target.count(-1) != 0)
            return 8;
        if (const int failure = asc_stl_test::check_table_clear(target, seed))
            return failure;
        auto fresh = target.insert(seed);
        if (const int failure = asc_stl_test::check_reinserted(target, fresh))
            return failure;
    }
    return state.allocations == state.deallocations ? 0 : 12;
}

CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_no_inline int check_no_space(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<int>;
    using table = asc::std::unordered_set<int, collide, equal, allocator>;
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table target{allocator(&state)};
        if (!target.insert(seed).second)
            return 18;
        state.offset = sizeof(state.bytes);
        auto no_space = target.insert(seed + 1);
        if (no_space.second || no_space.first != target.end() || target.size() != 1 || target.count(seed) != 1)
            return 17;
    }
    return state.allocations == state.deallocations ? 0 : 19;
}

CANN_ASC_STL_HOST_SIMT_API int check(int seed, void* workspace)
{
    const int normal = check_values(seed, workspace);
    return normal != 0 ? normal : check_no_space(seed, workspace);
}
}  // namespace asc_stl_test_unordered_set

#endif  // asc_stl_lib_guard_test_cases_asc_std_unordered_set_device_checks_h
