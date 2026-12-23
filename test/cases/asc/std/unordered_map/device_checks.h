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

#ifndef asc_stl_lib_guard_test_cases_asc_std_unordered_map_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_unordered_map_device_checks_h

#include <asc/std/unordered_map>
#include "../../../../support/inline_arena_allocator.h"

namespace asc_stl_test_unordered_map {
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

// Compare device results after the container operation has finished.
CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_NO_INLINE bool equals_expected(int got, int expected)
{
    return got == expected;
}

CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_NO_INLINE int check_values(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<asc::std::__arena_pair<const int, int>>;
    using table = asc::std::unordered_map<int, int, collide, equal, allocator>;
    using value = typename table::value_type;
    static_assert(
        asc::std::is_same_v<decltype(value::first), const int> && asc::std::is_same_v<decltype(value::second), int>);
    static_assert(asc::std::is_same_v<table::size_type, __SIZE_TYPE__> && table::size_type(-1) > 0);
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table a{allocator(&state)};
        const table& observed = a;
        if (observed.bucket_count() == 0 || observed.size() != 0)
            return 13;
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
        if (a.bucket_count() < a.size())
            return 4;
        unsigned visited = 0;
        unsigned members = 0;
        for (auto it = a.begin(); it != a.end(); ++it) {
            const int key = it->first;
            if (key < 0 || key >= 19 || (members & (1u << key)))
                return 6;
            members |= 1u << key;
            ++visited;
        }
        if (visited != a.size() || members != (1u << 19) - 1 || a.find(23) != a.end())
            return 7;
        auto found = a.find(seed);
        if (found == a.end() || found->first != seed || !equals_expected(found->second, -seed))
            return 14;
        table moved(static_cast<table&&>(a));
        table target{allocator(&state)};
        target.insert(value(-1, 2));
        target = static_cast<table&&>(moved);
        if (!a.empty() || !moved.empty() || target.size() != 19 || target.count(-1) != 0)
            return 8;
        const int mapped = target[31];
        if (!equals_expected(mapped, 0))
            return 10;
        if (!equals_expected(static_cast<int>(target.size()), 20))
            return 20;
        if (!equals_expected(static_cast<int>(target.count(31)), 1))
            return 21;
        const auto buckets = target.bucket_count();
        target.clear();
        target.clear();
        if (target.bucket_count() != buckets || target.count(seed) != 0)
            return 15;
        if (!target.empty() || target.begin() != target.end() || target.find(7) != target.end())
            return 11;
        auto fresh = target.insert(value(seed, 123));
        typename table::iterator current = target.begin();
        if (!fresh.second || current != fresh.first || ++current != target.end() || target.size() != 1)
            return 16;
    }
    return state.allocations == state.deallocations ? 0 : 12;
}

CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_NO_INLINE int check_no_space(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<asc::std::__arena_pair<const int, int>>;
    using table = asc::std::unordered_map<int, int, collide, equal, allocator>;
    using value = typename table::value_type;
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table target{allocator(&state)};
        if (!target.insert(value(seed, 123)).second)
            return 18;
        state.offset = sizeof(state.bytes);
        auto no_space = target.insert(value(seed + 1, 99));
        if (no_space.second || no_space.first != target.end() || target.size() != 1 || target.count(seed) != 1)
            return 17;
    }
    return state.allocations == state.deallocations ? 0 : 19;
}

struct immovable {
    int value;
    CANN_ASC_STL_HOST_SIMT_API immovable() noexcept : value(11)
    {}
    immovable(const immovable&) = delete;
    immovable(immovable&&) = delete;
};

CANN_ASC_STL_HOST_SIMT_API int check(int seed, void* workspace)
{
    using allocator = asc_stl_test::inline_arena_allocator<asc::std::__arena_pair<const int, immovable>>;
    using table = asc::std::unordered_map<int, immovable, collide, equal, allocator>;
    auto& state = asc_stl_test::start_inline_arena(workspace);
    {
        table index{allocator(&state)};
        auto& entry = index[seed];
        if (entry.value != 11)
            return 22;
        entry.value = 42;
        const auto allocations = state.allocations;
        if (&index[seed] != &entry || index[seed].value != 42 || state.allocations != allocations)
            return 23;
    }
    if (state.allocations != state.deallocations)
        return 24;
    const int normal = check_values(seed, workspace);
    return normal != 0 ? normal : check_no_space(seed, workspace);
}
}  // namespace asc_stl_test_unordered_map

#endif  // asc_stl_lib_guard_test_cases_asc_std_unordered_map_device_checks_h
