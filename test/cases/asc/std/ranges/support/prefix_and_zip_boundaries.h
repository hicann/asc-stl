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

#ifndef asc_stl_lib_guard_test_cases_asc_std_ranges_support_prefix_and_zip_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_ranges_support_prefix_and_zip_boundaries_h

#include <asc/std/array>
#include <asc/std/ranges>
#include <asc/std/span>
#include <asc/std/tuple>
#include <asc/std/type_traits>
#include <asc/std/utility>

namespace asc_stl_test_ranges {
namespace prefix_and_zip {
namespace r = ::asc::std::ranges;
namespace s = ::asc::std;

struct sentinel {
    int* stop = nullptr;
    asc_stl_lib_api friend bool operator==(int* i, sentinel s)
    {
        return i == s.stop;
    }
    asc_stl_lib_api friend bool operator==(sentinel s, int* i)
    {
        return i == s;
    }
    asc_stl_lib_api friend bool operator!=(int* i, sentinel s)
    {
        return !(i == s);
    }
    asc_stl_lib_api friend bool operator!=(sentinel s, int* i)
    {
        return !(s == i);
    }
};

struct threshold {
    int limit = 0;
    asc_stl_lib_api bool operator()(int item) const
    {
        return item < limit;
    }
};
struct minus_one {
    asc_stl_lib_api int operator()(int item) const
    {
        return item - 1;
    }
};
struct tagged_range : r::view_base {
    int* first = nullptr;
    int* last = nullptr;
    asc_stl_lib_api int* begin() const
    {
        return first;
    }
    asc_stl_lib_api int* end() const
    {
        return last;
    }
};

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_subrange_access(int (&values)[3], int seed)
{
    using base = r::subrange<int*, int*>;
    base contiguous(values, values + 3);
    r::view_interface<base>& api = contiguous;
    const r::view_interface<base>& capi = contiguous;
    if (api.empty() || capi.empty() || api.size() != 3 || capi.size() != 3 || api.data() != values ||
        capi.data() != values || &api.front() != values || &capi.front() != values || &api.back() != values + 2 ||
        &capi.back() != values + 2)
        return 6;
    api[2] = seed + 1;
    return capi[0] == seed && capi[2] == seed + 1 ? 0 : 7;
}

asc_stl_lib_api int subranges(int seed)
{
    int values[] = {seed, -seed, 0};
    using stored = r::subrange<int*, sentinel, r::subrange_kind::sized>;
    using unsized = r::subrange<int*, sentinel, r::subrange_kind::unsized>;
    static_assert(r::sized_range<stored> && !r::sized_range<unsized>);
    stored section(values, sentinel{values + 3}, 3);
    unsized input(values, sentinel{values + 3});
    if (input.begin() != values || input.end().stop != values + 3 || section.empty() || section.size() != 3)
        return 1;
    if (&section.advance(0) != &section || section.begin() != values)
        return 2;
    const auto snapshot = section.next(2);
    auto suffix = stored(input, 3).next(4);
    if (snapshot.size() != 1 || snapshot.begin() != values + 2 || section.size() != 3 || !suffix.empty() ||
        suffix.size() != 0 || suffix.begin() != suffix.end())
        return 3;
    auto restored = suffix.prev(3);
    if (restored.begin() != values || restored.size() != 3 || !suffix.empty())
        return 4;
    section.advance(8).advance(-1);
    if (section.size() != 1 || section.begin() != values + 2 || section.end().stop != values + 3)
        return 5;
    return check_subrange_access(values, seed);
}

template <class InputType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_while_prefix(int (&values)[2], InputType& input, int seed)
{
    using base = r::subrange<int*, int*>;
    using empty = r::empty_view<int>;
    r::take_while_view<empty, threshold> default_while;
    r::take_while_view<base, threshold> reject(input, threshold{seed}), accept(input, threshold{seed + 2});
    const auto& ca = accept;
    if (default_while.begin() != default_while.end() || reject.begin() != reject.end() || ca.begin() != values ||
        ca.begin() + 1 == ca.end() || ca.begin() + 2 != ca.end() || reject.pred()(seed) || !ca.pred()(seed + 1) ||
        ca.base().begin() != values || s::move(accept).base().end() != values + 2)
        return 2;
    return 0;
}

template <class InputType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_mapped_prefix(int (&values)[2], InputType& input, int seed)
{
    using base = r::subrange<int*, int*>;
    using empty = r::empty_view<int>;
    r::transform_view<empty, minus_one> default_transform;
    r::transform_view<base, minus_one> mapped(input, minus_one{});
    const auto& cx = mapped;
    if (default_transform.begin() != default_transform.end() || default_transform.size() != 0 ||
        *mapped.begin() != seed - 1 || cx.begin()[1] != seed || cx.end() - cx.begin() != 2 ||
        mapped.end() - mapped.begin() != 2 || mapped.size() != 2 || cx.size() != 2 || cx.base().begin() != values ||
        s::move(mapped).base().end() != values + 2)
        return 3;
    return 0;
}

asc_stl_lib_api int prefixes(int seed)
{
    int values[] = {seed, seed + 1};
    using base = r::subrange<int*, int*>;
    using empty = r::empty_view<int>;
    const base input(values, values + 2);
    r::take_view<empty> default_take;
    r::take_view<base> none(input, 0), many(input, 3);
    const auto& cm = many;
    if (!default_take.base().empty() || none.begin() != none.end() || none.size() != 0 || cm.begin() != values ||
        many.end() != values + 2 || cm.end() != values + 2 || cm.size() != 2 || cm.base().begin() != values ||
        s::move(many).base().end() != values + 2)
        return 1;
    if (const int failure = check_while_prefix(values, input, seed))
        return failure;
    return check_mapped_prefix(values, input, seed);
}

template <class RefType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_prefix_adaptors(RefType& ref, int seed)
{
    auto dropped = r::views::drop(ref, 3);
    auto kept = r::views::take(ref, 0);
    auto suffix = ref | r::views::drop_while(threshold{seed + 1});
    auto prefix = ref | r::views::take_while(threshold{-seed});
    auto rejected = ref | r::views::filter(threshold{-seed});
    if (!dropped.empty() || !kept.empty() || suffix.begin() != suffix.end() || prefix.begin() != prefix.end() ||
        rejected.begin() != rejected.end())
        return 2;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_zip_adaptors(
    r::ref_view<s::array<int, 2>>& ref, r::single_view<int>& one, s::span<int>& empty, int seed)
{
    using single = r::single_view<int>;
    r::zip_view<single, single> defaults;
    if (defaults.size() != 1 || s::get<0>(*defaults.begin()) != 0 || s::get<1>(*defaults.begin()) != 0)
        return 4;
    r::ref_view<single> single_ref(one);
    r::zip_view<r::ref_view<s::array<int, 2>>, decltype(single_ref)> two_one(ref, single_ref);
    const auto& zipped = two_one;
    if (two_one.size() != 1 || zipped.size() != 1 || zipped.end() - zipped.begin() != 1 ||
        two_one.begin() == two_one.end() || s::get<0>(*zipped.begin()) != seed || s::get<1>(*zipped.begin()) != seed)
        return 5;
    auto zero = r::views::zip(ref, empty);
    return zero.size() == 0 && zero.begin() == zero.end() ? 0 : 6;
}

asc_stl_lib_api int adaptors(int seed)
{
    using raw = s::array<int, 2>;
    static_assert(r::view<tagged_range> && !r::view<raw> && !r::view<r::view_base>);
    static_assert(r::viewable_range<raw&> && r::viewable_range<raw> && !r::viewable_range<int>);
    static_assert(s::is_same_v<r::views::all_t<raw&>, r::ref_view<raw>> &&
        s::is_same_v<r::views::all_t<raw>, r::owning_view<raw>>);
    raw values{{seed, -seed}};
    auto ref = r::views::all(values);
    auto owned = r::views::all(raw{{seed + 1, seed + 2}});
    auto common = r::views::common(ref);
    auto empty = r::views::counted(values.data(), 0);
    if (&ref.base() != &values || owned.front() != seed + 1 || common.begin() != values.data() ||
        common.end() != values.data() + 2 || empty.begin() != empty.end())
        return 1;
    if (const int failure = check_prefix_adaptors(ref, seed))
        return failure;
    auto reversed = r::views::reverse(ref);
    auto mapped = ref | r::views::transform(minus_one{});
    auto iota = r::views::iota(seed, seed);
    auto repeat = r::views::repeat(seed, 0);
    auto one = r::views::single(seed);
    if (*reversed.begin() != -seed || mapped[1] != -seed - 1 || iota.begin() != iota.end() ||
        repeat.begin() != repeat.end() || one.end() - one.begin() != 1 || *one.begin() != seed)
        return 3;
    return check_zip_adaptors(ref, one, empty, seed);
}

asc_stl_lib_api int check(int seed)
{
    if (int status = subranges(seed))
        return status;
    if (int status = prefixes(seed))
        return 10 + status;
    if (int status = adaptors(seed))
        return 20 + status;
    return 0;
}
}  // namespace prefix_and_zip
}  // namespace asc_stl_test_ranges

#endif  // asc_stl_lib_guard_test_cases_asc_std_ranges_support_prefix_and_zip_boundaries_h
