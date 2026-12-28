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

#ifndef asc_stl_lib_guard_test_cases_asc_std_ranges_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_ranges_device_checks_h

#include <asc/std/ranges>

#include "support/prefix_and_zip_boundaries.h"
#include "support/range_category_boundaries.h"
#include "support/view_access_boundaries.h"
#include "views_checks.h"
#include "support/member_data_qualification.h"

namespace asc_stl_test_ranges {
struct even {
    asc_stl_lib_api bool operator()(int n) const
    {
        return n % 2 == 0;
    }
};
struct square {
    asc_stl_lib_api int operator()(int n) const
    {
        return n * n;
    }
};

struct move_only_value {
    int n;
    asc_stl_lib_api explicit move_only_value(int value) noexcept : n(value)
    {}
    move_only_value(const move_only_value&) = delete;
    asc_stl_lib_api move_only_value(move_only_value&&) = default;
    asc_stl_lib_api move_only_value& operator=(move_only_value&&) = default;
};

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_prefix_endpoints(int (&data)[4], int seed)
{
    namespace r = ::asc::std::ranges;
    const auto below = [seed](int x) { return x < seed; };
    auto base = r::views::all(data);
    auto prefix = r::views::take_while(base, below);
    auto first = prefix.begin();
    if (first == prefix.end() || *first != seed - 2 || *++first != seed - 1 || ++first != prefix.end())
        return 1;
    auto suffix = r::views::drop_while(base, below);
    if (suffix.begin() != data + 2 || suffix.end() != data + 4)
        return 2;
    const auto dropped = r::views::drop(base, 2);
    const auto taken = r::views::take(base, 2);
    const auto empty = r::views::take(base, 0);
    if (dropped.begin() != data + 2 || dropped.end() != data + 4 || taken.begin() != data || taken.end() != data + 2 ||
        taken.size() != 2 || !empty.empty() || empty.begin() != empty.end())
        return 3;
    auto filtered = r::views::filter(base, below);
    auto step = filtered.begin();
    if (step == filtered.end() || *step != seed - 2 || *++step != seed - 1 || ++step != filtered.end())
        return 4;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_common_endpoints(int (&data)[4])
{
    namespace s = ::asc::std;
    namespace r = ::asc::std::ranges;
    using split_range = r::subrange<s::counted_iterator<int*>, s::default_sentinel_t>;
    split_range counted(s::counted_iterator<int*>{data, 4}, s::default_sentinel);
    r::common_view<split_range> common(counted);
    int visited = 0;
    for (auto current = common.begin(), finish = common.end(); current != finish; ++current) {
        if (visited == 4 || *current != data[visited++])
            return 5;
    }
    if (visited != 4 || common.size() != 4 || common.base().begin().base() != data ||
        common.base().begin().count() != 4)
        return 6;
    return 0;
}

asc_stl_lib_api int check_zip_and_owning_endpoints(int seed)
{
    namespace s = ::asc::std;
    namespace r = ::asc::std::ranges;
    auto one = r::single_view<int>(seed);
    auto two = r::single_view<int>(seed + 1);
    r::zip_view<decltype(one), decltype(two)> zip(one, two);
    auto pair = zip.begin();
    if (zip.size() != 1 || pair == zip.end() || s::get<0>(*pair) != seed || s::get<1>(*pair) != seed + 1 ||
        ++pair != zip.end() || one.size() != 1 || one.data() != one.begin() || one.end() != one.begin() + 1)
        return 8;
    using array = s::array<int, 2>;
    r::owning_view<array> owned(array{{0, 0}});
    owned = r::owning_view<array>(array{{seed, -seed}});
    if (owned.size() != 2 || owned.front() != seed || owned.back() != -seed)
        return 9;
    static_assert(s::is_same_v<r::borrowed_iterator_t<r::owning_view<array>>, r::dangling>);
    static_assert(s::is_nothrow_constructible_v<r::dangling, decltype(owned.begin())>);
    return 0;
}

asc_stl_lib_api int endpoints(int seed)
{
    if (!qualified_member_data(seed))
        return 71;
    namespace s = ::asc::std;
    namespace r = ::asc::std::ranges;
    auto repeated = r::views::repeat(move_only_value(seed), 4);
    auto prefix_view = r::views::take(s::move(repeated), 3);
    auto tail_view = r::views::drop(s::move(prefix_view), 1);
    if (tail_view.size() != 2 || (*tail_view.begin()).n != seed)
        return 72;
    int data[] = {seed - 2, seed - 1, seed, seed + 1};
    if (const int failure = check_prefix_endpoints(data, seed))
        return failure;
    if (const int failure = check_common_endpoints(data))
        return failure;
    const auto no_values = r::subrange(data, data);
    auto slice = r::subrange(data, data + 4);
    const r::view_interface<decltype(slice)>& interface = slice;
    if (no_values.begin() != no_values.end() || interface.empty() || interface.data() != data ||
        interface.size() != 4 || interface.front() != seed - 2 || interface.back() != seed + 1 ||
        interface[1] != seed - 1)
        return 7;
    return check_zip_and_owning_endpoints(seed);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_view_slices(int (&raw)[7], int size)
{
    auto source = asc::std::ranges::views::counted(raw + 0, size);
    for (int cut = 0; cut <= 8; ++cut) {
        const int used = cut < size ? cut : size;
        auto head = source | asc::std::ranges::views::take(cut);
        auto tail = source | asc::std::ranges::views::drop(cut);
        if (head.size() != static_cast<unsigned>(used) || tail.size() != static_cast<unsigned>(size - used))
            return 1;
        auto transformed = tail | asc::std::ranges::views::reverse | asc::std::ranges::views::filter(even{}) |
            asc::std::ranges::views::transform(square{});
        int expected_index = size;
        for (int value : transformed) {
            while (expected_index > used && raw[expected_index - 1] % 2 != 0)
                --expected_index;
            if (expected_index == used)
                return 2;
            --expected_index;
            if (value != raw[expected_index] * raw[expected_index])
                return 3;
        }
        while (expected_index > used)
            if (raw[--expected_index] % 2 == 0)
                return 4;
        auto zipped = asc::std::ranges::views::zip(head, tail);
        unsigned pairs = 0;
        for (auto pair : zipped) {
            if (asc::std::get<0>(pair) != raw[pairs] || asc::std::get<1>(pair) != raw[used + pairs])
                return 5;
            ++pairs;
        }
        if (pairs != zipped.size() || pairs != static_cast<unsigned>(used < size - used ? used : size - used))
            return 6;
    }
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (int result = prefix_and_zip::check(seed))
        return 100 + result;
    if (int result = category_boundaries::check(seed))
        return 60 + result;
    if (int result = check_view_access_boundaries(seed))
        return 80 + result;
    if (int result = check_views(seed))
        return 20 + result;
    if (int result = endpoints(seed))
        return 40 + result;
    int raw[] = {-3, -2, -1, seed - 7, 1, 2, 3};
    for (int size = 0; size <= 7; ++size) {
        if (const int failure = check_view_slices(raw, size))
            return failure;
    }
    return 0;
}
}  // namespace asc_stl_test_ranges

#endif  // asc_stl_lib_guard_test_cases_asc_std_ranges_device_checks_h
