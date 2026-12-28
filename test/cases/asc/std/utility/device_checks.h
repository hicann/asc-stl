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

#ifndef asc_stl_lib_guard_test_cases_asc_std_utility_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_utility_device_checks_h

#include <asc/std/utility>
#include "support/pair_piecewise_regression.h"

namespace asc_stl_test_utility {

enum class signed_code : short { negative = -9 };

template <class T, class = void>
struct accepts_as_const : asc::std::false_type {};
template <class T>
struct accepts_as_const<T, asc::std::void_t<decltype(asc::std::as_const(asc::std::declval<T>()))>>
    : asc::std::true_type {};

struct copy_preferred {
    copy_preferred(const copy_preferred&) = default;
    copy_preferred(copy_preferred&&) noexcept(false);
};

asc_stl_lib_api int select_sign(int value)
{
    if (value < 0)
        return -1;
    if (value >= 0)
        return value > 0;
    return (asc::std::unreachable(), 0);
}

struct move_probe {
    int value;
    asc_stl_lib_api explicit move_probe(int x) noexcept : value(x)
    {}
    asc_stl_lib_api move_probe(const move_probe&) = default;
    asc_stl_lib_api move_probe(move_probe&& source) noexcept : value(source.value)
    {
        source.value = -1;
    }
    friend asc_stl_lib_api void swap(move_probe& left, move_probe& right) noexcept
    {
        asc::std::swap(left.value, right.value);
    }
};

asc_stl_lib_api bool check_pair_references(int seed)
{
    namespace s = asc::std;
    move_probe x(seed), y(3);
    using view = s::pair<move_probe&, int>;
    const view first(x, 0);
    s::pair<move_probe, long> copied(s::move(first));
    if (x.value != seed || copied.first.value != seed || &s::get<move_probe&>(s::move(first)) != &x)
        return false;
    view second(y, 1);
    view other(x, 0);
    s::swap(other, second);
    int a = 0, b = 1;
    s::pair<int&, int&> dest(a, b);
    const s::pair<int&, int&> src(x.value, y.value);
    dest = src;
    return a == 3 && b == seed && &s::get<0>(s::move(dest)) == &a && &s::get<1>(s::move(src)) == &y.value;
}

asc_stl_lib_api int check_unsigned_and_swap()
{
    using asc::std::swap;
    const unsigned large = ~0U;
    if (asc::std::cmp_equal(-1, large) || !asc::std::cmp_not_equal(large, -1) || !asc::std::cmp_less(-1, large) ||
        asc::std::cmp_less(large, -1) || !asc::std::cmp_greater(large, -1) || !asc::std::cmp_greater_equal(0U, 0) ||
        !asc::std::cmp_less_equal(0, 0U) || !asc::std::in_range<unsigned char>(255U) ||
        asc::std::in_range<unsigned char>(256U) || asc::std::in_range<unsigned char>(-1) ||
        asc::std::to_underlying(signed_code::negative) != -9)
        return 2;

    int left[] = {1, 3};
    int right[] = {4, 7};
    swap(left, right);
    if (left[0] != 4 || left[1] != 7 || right[0] != 1 || right[1] != 3)
        return 3;
    return 0;
}

asc_stl_lib_api int check_pair_assignment(int seed)
{
    auto pair1 = asc::std::make_pair(-3, 8U);  // NOLINT(build/include_what_you_use)
    asc::std::pair<int, unsigned> pair2(4, 6);
    pair1.swap(pair2);
    if (asc::std::get<0>(pair1) != 4 || asc::std::get<unsigned>(pair2) != 8 || pair1 == pair2)
        return 4;
    using pair_type = decltype(pair1);
    const pair_type earlier(seed, 1), later(seed, 2);
    pair1 = earlier;
    if (!(pair1 < later) || later < pair1 || !(pair1 == earlier))
        return 5;
    pair2 = pair_type(seed - 1, 9);
    if (!(pair2 < pair1) || pair2.first != seed - 1 || pair2.second != 9)
        return 6;
    return 0;
}

asc_stl_lib_api void check_pair_traits()
{
    namespace s = asc::std;
    static_assert(
        s::is_empty_v<s::in_place_index_t<0>> && !s::is_same_v<s::in_place_index_t<0>, s::in_place_index_t<1>>);
    static_assert(s::is_nothrow_default_constructible_v<s::in_place_index_t<0>> &&
        !s::is_constructible_v<s::in_place_index_t<0>, int>);
    static_assert(s::is_empty_v<s::in_place_t> && !s::is_same_v<s::in_place_t, s::in_place_type_t<int>>);
    static_assert(s::is_nothrow_default_constructible_v<s::in_place_t> && !s::is_constructible_v<s::in_place_t, int>);
    static_assert(s::is_same_v<decltype(s::in_place_type<const int>), const s::in_place_type_t<const int>>);
    static_assert(!s::is_same_v<s::in_place_type_t<int>, s::in_place_type_t<const int>>);
    static_assert(s::is_nothrow_default_constructible_v<s::in_place_type_t<int>> &&
        !s::is_constructible_v<s::in_place_type_t<int>, int>);
    using ref_pair = s::pair<const int&, unsigned>;
    static_assert(s::is_same_v<ref_pair::first_type, const int&> && !s::is_same_v<ref_pair::first_type, int>);
    static_assert(s::is_same_v<ref_pair::second_type, unsigned> && !s::is_same_v<ref_pair::second_type, int>);
    static_assert(s::is_same_v<decltype(s::piecewise_construct), const s::piecewise_construct_t>);
    static_assert(s::is_nothrow_default_constructible_v<s::piecewise_construct_t> &&
        !s::is_constructible_v<s::piecewise_construct_t, int>);
    static_assert(s::is_trivially_destructible_v<s::piecewise_construct_t>);
    static_assert(accepts_as_const<int&>::value && !accepts_as_const<int&&>::value);
    static_assert(s::is_same_v<decltype(s::declval<int&>()), int&> && s::is_same_v<decltype(s::declval<void>()), void>);
    static_assert(s::is_same_v<decltype(s::forward<int>(s::declval<int&>())), int&&>);
    static_assert(s::is_same_v<decltype(s::move_if_noexcept(s::declval<copy_preferred&>())), const copy_preferred&>);
    static_assert(s::is_same_v<decltype(s::in_place), const s::in_place_t>);
    static_assert(s::is_same_v<decltype(s::in_place_index<0>), const s::in_place_index_t<0>>);
    static_assert(!s::is_same_v<decltype(s::in_place_index<0>), decltype(s::in_place_index<1>)>);
    static_assert(s::is_same_v<typename s::integer_sequence<short, -2, 0, 3>::value_type, short>);
    static_assert(s::integer_sequence<short, -2, 0, 3>::size() == 3 && s::integer_sequence<short>::size() == 0);
    static_assert(s::is_same_v<s::index_sequence<>, s::integer_sequence<s::size_t>>);
    static_assert(s::is_same_v<s::index_sequence_for<>, s::index_sequence<>>);
    static_assert(s::is_same_v<s::index_sequence_for<int, int, float>, s::index_sequence<0, 1, 2>>);
    static_assert(s::is_same_v<s::make_index_sequence<1>, s::index_sequence<0>>);
    static_assert(s::is_same_v<s::make_integer_sequence<signed char, 0>, s::integer_sequence<signed char>>);
    static_assert(s::is_same_v<s::make_integer_sequence<int, 3>, s::integer_sequence<int, 0, 1, 2>>);
    static_assert(s::is_same_v<decltype(s::to_underlying(signed_code::negative)), short>);
    static_assert(noexcept(s::unreachable()) && s::is_same_v<decltype(s::unreachable()), void>);
}

asc_stl_lib_api int check_sign_and_comparison(int seed)
{
    namespace s = asc::std;
    if (select_sign(-seed) != -1 || select_sign(0) != 0 || select_sign(seed) != 1)
        return 7;
    if (!s::cmp_equal(0, 0U) || s::cmp_not_equal(0U, 0) || s::cmp_greater(-1, 0U) || s::cmp_greater_equal(-1, 0U) ||
        s::cmp_less_equal(0U, -1) || s::cmp_less(0U, 0))
        return 8;
    return 0;
}

asc_stl_lib_api constexpr bool check_pair_relations(int seed)
{
    namespace s = asc::std;
    using coordinate = s::pair<int, int>;
    const coordinate low(0, 7), first(1, seed & 1), same(1, seed & 1), last(1, 2);
    if (first != same || first > same || !(first <= same) || !(first >= same))
        return false;
    if (!(first > low) || first <= low || low >= first || !(low != first))
        return false;
    // Qualified calls also require a named operator!= in C++20.
    return s::operator!=(first, last) && s::operator>(last, first) && s::operator<=(first, last) &&
        !s::operator>=(first, last) && !(first > last);
}

static_assert(check_pair_relations(2));

#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
asc_stl_lib_api constexpr bool check_pair_unordered(int seed)
{
    namespace s = asc::std;
    using point = s::pair<float, int>;
    const point normal(1.0F, seed);
    const point unordered(__builtin_nanf(""), 0);
    const auto result = unordered <=> normal;
    if (result == 0 || result < 0 || result > 0 || unordered == normal || !(unordered != normal))
        return false;
    if (unordered < normal || unordered > normal || unordered <= normal || unordered >= normal)
        return false;
    const s::pair<int, float> a(seed, 1.0F), b(seed, __builtin_nanf(""));
    return !(a < b || a > b || a <= b || a >= b) && (a <=> b) != 0;
}

static_assert(check_pair_unordered(7));
#endif

asc_stl_lib_api int check(int seed = 7)
{
    namespace s = asc::std;
    static_assert(
        asc::std::make_index_sequence<0>::size() == 0 && asc::std::make_integer_sequence<int, 5>::size() == 5);
    static_assert(
        asc::std::is_same_v<decltype(asc::std::forward_like<const int&>(asc::std::declval<int&>())), const int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::forward_like<int>(asc::std::declval<int&>())), int&&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::move_if_noexcept(asc::std::declval<int&>())), int&&>);
    int value = seed;
    const int& alias = asc::std::as_const(value);
    int& forwarded = s::forward<int&>(value);
    if (&alias != &value || &forwarded != &value || asc::std::exchange(value, -2) != 7 || value != -2)
        return 1;

    if (const int failure = check_unsigned_and_swap())
        return failure;
    if (const int failure = check_pair_assignment(seed))
        return failure;
    check_pair_traits();
    if (const int failure = check_sign_and_comparison(seed))
        return failure;
    int& old_value = value;
    if (s::exchange(value, old_value) != -2 || value != -2)
        return 9;
    auto made = s::make_pair(value, 0U);
    static_assert(s::is_same_v<decltype(made), s::pair<int, unsigned>>);
    made.first = 11;
    made.swap(made);
    if (made.first != 11 || made.second != 0 || value != -2)
        return 10;
#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
    if (!check_pair_unordered(seed))
        return 14;
#endif
    if (!check_pair_relations(seed))
        return 13;
    if (!check_pair_references(seed))
        return 12;
    if (!asc_stl_pair_piecewise_test::evaluate(seed))
        return 11;
    return 0;
}

}  // namespace asc_stl_test_utility

#endif  // asc_stl_lib_guard_test_cases_asc_std_utility_device_checks_h
