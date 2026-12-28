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

#ifndef asc_stl_lib_guard_test_cases_asc_std_ranges_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_ranges_simd_checks_h

#include <asc/std/ranges>
#include <asc/std/type_traits>

namespace asc_stl_test_ranges {
struct owning {
    short items[2];
    asc_stl_lib_api short* begin()
    {
        return items;
    }
    asc_stl_lib_api short* end()
    {
        return items + 2;
    }
};
struct opted_out : owning {};
struct prefix_one : asc::std::ranges::range_adaptor_closure<prefix_one> {
    template <class R>
    asc_stl_lib_api auto operator()(R&& range) const
    {
        return asc::std::ranges::views::take(range, 1);
    }
};
}  // namespace asc_stl_test_ranges
namespace asc::std::ranges {
template <>
inline constexpr bool disable_sized_range<asc_stl_test_ranges::opted_out> = true;
}
namespace asc_stl_test_ranges {
template <class FirstType, class MiddleType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_repeat_order(FirstType& first, MiddleType& middle)
{
    if (!(first < middle) || middle < first || first < first)
        return 9;
    if (!(first <= first && first <= middle) || middle <= first)
        return 10;
    if (!(middle > first) || first > middle || middle > middle)
        return 11;
    if (!(middle >= middle && middle >= first) || first >= middle)
        return 12;
    return 0;
}

asc_stl_lib_api int check_range_traits_and_access(int seed)
{
    namespace s = asc::std;
    namespace r = s::ranges;
    using fixed = const short(&)[2];
    static_assert(s::is_same_v<decltype(s::from_range), const s::from_range_t>);
    static_assert(s::is_empty_v<s::from_range_t> && s::is_default_constructible_v<s::from_range_t>);
    static_assert(s::is_same_v<r::borrowed_subrange_t<fixed>, r::subrange<const short*>> &&
        s::is_same_v<r::borrowed_subrange_t<owning>, r::dangling>);
    static_assert(r::disable_sized_range<opted_out> && !r::disable_sized_range<owning>);
    const short values[] = {static_cast<short>(seed), -1};
    const auto result = values | prefix_one{};
    static_assert(s::is_same_v<r::range_common_reference_t<fixed>, const short&>);
    static_assert(s::is_same_v<r::range_difference_t<fixed>, s::ptrdiff_t>);
    static_assert(s::is_same_v<r::range_reference_t<fixed>, const short&>);
    static_assert(s::is_same_v<r::range_rvalue_reference_t<fixed>, const short&&>);
    static_assert(s::is_same_v<r::range_size_t<fixed>, s::size_t>);
    static_assert(s::is_same_v<r::range_value_t<fixed>, short>);
    static_assert(s::is_same_v<r::sentinel_t<fixed>, const short*>);
    const auto& nothing = r::views::empty<short>;
    const auto again = nothing | prefix_one{};
    return result.size() == 1 && *result.begin() == seed && nothing.begin() == nothing.end() && nothing.size() == 0 &&
            again.begin() == again.end() ?
        0 :
        1;
}

template <class FirstType, class MiddleType, class LastType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_repeat_motion(
    FirstType& first, MiddleType& middle, LastType& last)
{
    using iter = decltype(first + 0);
    iter current = first;
    if (current++ != first || current != middle || &(++current) != &current || current - first != 2)
        return 5;
    if (last - first != 3 || first - last != -3 || last - 2 != middle || middle - 0 != middle)
        return 6;
    current = last;
    if (current-- != last || current - first != 2 || &(--current) != &current || current != middle)
        return 7;
    if (&(current -= 0) != &current || current != middle || (current -= 1) != first || (current -= -2) != first + 2)
        return 8;
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    namespace s = asc::std;
    namespace r = s::ranges;
    int source[] = {seed, -seed};
    const auto pipeline = r::views::drop(1) | r::views::take(1);
    const auto composed = source | pipeline;
    if (composed.size() != 1 || *composed.begin() != -seed || (source | r::views::take(0)).size() != 0)
        return 2;
    const auto view = r::views::repeat(-seed, 3);
    const auto first = view.begin(), last = view.end();
    using iter = decltype(view.begin());
    iter singular{}, singular_copy(singular);
    iter explicit_first(&*first), middle(&*first, 1);
    if (singular != singular_copy || explicit_first != first || middle - first != 1 || *middle != -seed)
        return 3;
    if (first + 0 != first || first + 3 != last || 2 + first != middle + 1)
        return 4;
    if (const int failure = check_repeat_motion(first, middle, last))
        return failure;
    if (const int failure = check_repeat_order(first, middle))
        return failure;
    const auto empty_repeat = r::views::repeat(seed, 0);
    if (static_cast<bool>(empty_repeat) || !static_cast<bool>(view))
        return 13;
    return check_range_traits_and_access(seed);
}
}  // namespace asc_stl_test_ranges

#endif  // asc_stl_lib_guard_test_cases_asc_std_ranges_simd_checks_h
