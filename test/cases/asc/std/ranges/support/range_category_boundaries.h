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

#ifndef asc_stl_lib_guard_test_cases_asc_std_ranges_support_range_category_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_ranges_support_range_category_boundaries_h

#include <asc/std/array>
#include <asc/std/ranges>
#include <asc/std/type_traits>

namespace asc_stl_test_ranges::category_boundaries {
namespace s = ::asc::std;
namespace r = ::asc::std::ranges;

using items = s::array<int, 2>;
using counted = r::subrange<s::counted_iterator<int*>, s::default_sentinel_t>;
using unbounded = r::subrange<int*, s::unreachable_sentinel_t, r::subrange_kind::unsized>;
using owned = r::owning_view<items>;
using backwards = r::subrange<s::reverse_iterator<int*>>;
static_assert(r::range<items> && !r::range<int>);
static_assert(r::input_range<const items> && !r::input_range<int>);
static_assert(r::forward_range<items> && !r::forward_range<int>);
static_assert(r::bidirectional_range<const items> && !r::bidirectional_range<int>);
static_assert(r::random_access_range<items> && !r::random_access_range<int>);
static_assert(r::contiguous_range<items> && !r::contiguous_range<r::iota_view<int, int>>);
static_assert(!s::is_invocable_v<decltype(r::data), r::iota_view<int, int>&>);
static_assert(!s::is_invocable_v<decltype(r::cdata), const r::iota_view<int, int>&>);
static_assert(s::is_same_v<decltype(s::declval<s::reverse_iterator<int*>&>().operator->()), int*>);
static_assert(!s::is_invocable_v<decltype(r::data), backwards&> && !s::is_invocable_v<decltype(r::cdata), backwards&>);
static_assert(s::is_invocable_v<decltype(r::data), int (&)[2]> && s::is_invocable_v<decltype(r::data), items&>);
static_assert(s::is_invocable_v<decltype(r::cdata), int (&)[2]> && s::is_invocable_v<decltype(r::cdata), const items&>);
static_assert(r::output_range<items, int> && !r::output_range<const items, int>);
static_assert(r::common_range<items> && !r::common_range<counted>);
static_assert(r::sized_range<items> && !r::sized_range<unbounded>);
static_assert(r::enable_view<counted> && !r::enable_view<items>);
static_assert(r::enable_borrowed_range<counted> && !r::enable_borrowed_range<items>);
static_assert(r::borrowed_range<items&> && !r::borrowed_range<owned>);
static_assert(
    s::is_same_v<r::borrowed_iterator_t<items&>, int*> && s::is_same_v<r::borrowed_iterator_t<owned>, r::dangling>);
static_assert(s::is_nothrow_constructible_v<r::dangling, int*, int> && !s::is_convertible_v<r::dangling, int*>);

template <class DataType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_constant_ranges(DataType& data, int seed)
{
    const items& read = data;
    s::array<int, 0> zero{};
    if (r::cbegin(zero) != r::cend(zero) || !r::empty(zero) || r::empty(data) || r::cbegin(read) != data.data() ||
        r::cend(read) != data.data() + 2 || r::cdata(zero) != zero.data() || r::cdata(read) != data.data() ||
        r::data(data) != data.data())
        return 1;
    if (r::rbegin(zero) != r::rend(zero) || r::crbegin(zero) != r::crend(zero) || *r::crbegin(read) != -seed ||
        r::crend(read).base() != data.data() || *r::rbegin(data) != -seed || r::rend(data).base() != data.data())
        return 2;
    const counted none(s::counted_iterator<int*>(data.data() + 2, 0), s::default_sentinel);
    r::common_view<counted> common(none);
    if (common.begin() != common.end() || common.size() || common.base().begin().base() != data.data() + 2 ||
        static_cast<decltype(common)&&>(common).base().begin().count() != 0)
        return 3;
    return 0;
}

asc_stl_lib_api int check_generated_ranges(int seed)
{
    const r::iota_view<int, int> empty_iota(-seed, -seed), crossing(-1, 2);
    const auto first = crossing.begin();
    const r::iota_view<int, int> rebuilt(first + 1, crossing.end());
    if (empty_iota.begin() != empty_iota.end() || empty_iota.size() != 0 || *first != -1 || crossing.size() != 3 ||
        crossing.end() - first != 3 || *rebuilt.begin() != 0 || rebuilt.size() != 2)
        return 6;
    const r::repeat_view<int, int> no_repeats(seed, 0), one(seed, 1);
    if (no_repeats.size() || no_repeats.begin() != no_repeats.end() || one.size() != 1 || *one.begin() != seed ||
        one.begin() + 1 != one.end())
        return 7;
    const r::single_view<int> single(s::in_place, 0);
    if (single.size() != 1 || *single.begin() != 0 || single.begin() + 1 != single.end())
        return 8;
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    items data{{seed, -seed}};
    if (const int failure = check_constant_ranges(data, seed))
        return failure;
    r::ref_view<items> ref(data);
    r::drop_view<decltype(ref)> unchanged(ref, 0), beyond(ref, 3);
    if (unchanged.begin() != data.data() || unchanged.size() != 2 || beyond.begin() != beyond.end() ||
        beyond.end() != data.data() + 2 || beyond.size() != 0)
        return 4;
    const auto always = [](int) { return true; };
    const auto never = [](int) { return false; };
    r::drop_while_view<decltype(ref), decltype(always)> all_skipped(ref, always);
    r::filter_view<decltype(ref), decltype(never)> all_rejected(ref, never);
    if (all_skipped.begin() != all_skipped.end() || all_rejected.begin() != all_rejected.end())
        return 5;
    if (const int failure = check_generated_ranges(seed))
        return failure;
    owned a(items{{seed, 0}}), b(items{{-seed, seed}});
    static_assert(!s::is_copy_constructible_v<owned> && !s::is_copy_assignable_v<owned>);
    static_assert(s::is_move_constructible_v<owned> && s::is_move_assignable_v<owned>);
    if (&(a = static_cast<owned&&>(b)) != &a || a.front() != -seed || a.back() != seed)
        return 9;
    return 0;
}

}  // namespace asc_stl_test_ranges::category_boundaries
#endif  // asc_stl_lib_guard_test_cases_asc_std_ranges_support_range_category_boundaries_h
