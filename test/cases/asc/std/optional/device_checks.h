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

#ifndef asc_stl_lib_guard_test_cases_asc_std_optional_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_optional_device_checks_h

#include <asc/std/optional>
#include <asc/std/type_traits>
#include "../../../../support/vocabulary_copy_test.h"

namespace asc_stl_test_optional {

template <class Left, class Right>
asc_stl_lib_api bool ordered(const Left& left, const Right& right, int cmp)
{
    return (left == right) == (cmp == 0) && (left != right) == (cmp != 0) && (left < right) == (cmp < 0) &&
        (left <= right) == (cmp <= 0) && (left > right) == (cmp > 0) && (left >= right) == (cmp >= 0);
}

struct comparison_value {
    int value;
    friend asc_stl_lib_api bool operator!=(const comparison_value& x, const comparison_value& y) noexcept
    {
        return x.value != y.value;
    }
    friend asc_stl_lib_api bool operator>(const comparison_value& x, const comparison_value& y) noexcept
    {
        return x.value > y.value;
    }
    friend asc_stl_lib_api bool operator>=(const comparison_value& x, const comparison_value& y) noexcept
    {
        return x.value >= y.value;
    }
    friend asc_stl_lib_api void swap(comparison_value& x, comparison_value& y) noexcept
    {
        const int saved = x.value;
        x.value = y.value;
        y.value = saved;
    }

    asc_stl_lib_api explicit comparison_value(int n) noexcept : value(n)
    {}
    comparison_value(const comparison_value&) = delete;
    comparison_value& operator=(const comparison_value&) = delete;
    asc_stl_lib_api comparison_value(comparison_value&&) = default;
};

asc_stl_lib_api int conversion_boundaries(int seed)
{
    namespace s = ::asc::std;
    using source = s::optional<int>;
    using flag = s::optional<bool>;
    static_assert(!s::is_constructible_v<s::optional<const int&>, int>);
    static_assert(!s::is_constructible_v<s::optional<const int&>, short&>);
    static_assert(!s::is_assignable_v<source&, int*>);
    const source missing, zero(0);
    flag value(missing), moved(source{0});
    if (value || !moved || *moved)
        return 1;
    value = zero;
    if (!value || *value)
        return 2;
    value = source(seed);
    if (!value || !*value)
        return 3;
    s::optional<source> nested;
    nested = missing;
    if (!nested || *nested)
        return 4;
    s::optional<comparison_value> a(s::in_place, seed), b(s::in_place, 0);
    if (!(a != b && a > b && a >= b))
        return 5;
    a.swap(b);
    if (a->value != 0 || b->value != seed)
        return 6;
    int x = seed, y = 0;
    s::optional<int&> lhs(x), rhs(y);
    using s::swap;
    swap(lhs, rhs);
    return &*lhs == &y && &*rhs == &x ? 0 : 7;
}

asc_stl_lib_api int check_state_combinations()
{
    namespace s = ::asc::std;
    for (int i = 0; i != 3; ++i) {
        for (int j = 0; j != 3; ++j) {
            s::optional<int> left;
            s::optional<short> right;
            if (i != 0)
                left.emplace(i - 1);
            if (j != 0)
                right.emplace(static_cast<short>(j - 1));
            if (!ordered(left, right, i - j) || !ordered(right, left, j - i))
                return 1;
        }
    }
    return 0;
}

asc_stl_lib_api int check_borrowed_state(int seed)
{
    namespace s = ::asc::std;
    using borrowed = s::optional<int&>;
    static_assert(!s::is_constructible_v<borrowed, int&&> && !s::is_constructible_v<borrowed, const int&>);
    static_assert(s::is_same_v<borrowed::value_type, int>);
    int first = seed, second = 0;
    borrowed x(first), y(second), none;
    const borrowed saved(x);
    if (&(x = y) != &x || x.operator->() != &second || &*saved != &first)
        return 6;
    *x = -seed;
    if (!x.has_value() || !static_cast<bool>(saved) || second != -seed || first != seed)
        return 7;
    x = none;
    return x || x.has_value() || !y ? 8 : 0;
}

asc_stl_lib_api int state_boundaries(int seed)
{
    namespace s = ::asc::std;
    if (const int failure = check_state_combinations())
        return failure;

    s::optional<int> a, b;
    a.swap(b);
    if (a.has_value() || static_cast<bool>(b))
        return 2;
    int& inserted = a.emplace(seed);
    b.emplace(0);
    if (&inserted != a.operator->() || *b != 0)
        return 3;
    a.swap(b);
    const auto& read = a;
    static_assert(s::is_same_v<decltype(*s::move(read)), const int&&>);
    static_assert(s::is_same_v<decltype(*s::move(b)), int&&>);
    if (read.operator->() != &*read || *s::move(read) != 0 || *s::move(b) != seed)
        return 4;
    const s::optional<short> missing;
    if (&(a = missing) != &a || a.has_value() || read.value_or(short{-3}) != -3 ||
        s::move(b).value_or(short{-3}) != seed)
        return 5;

    return check_borrowed_state(seed);
}

asc_stl_lib_api int check_reference_conversion(int seed)
{
    const int zero = seed - 7;
    auto wrapped_zero = asc::std::make_optional(zero);
    static_assert(asc::std::is_same_v<decltype(wrapped_zero), asc::std::optional<int>>);
    if (!wrapped_zero.has_value() || *wrapped_zero != 0 || wrapped_zero == asc::std::nullopt)
        return 9;
    wrapped_zero = asc::std::nullopt;
    wrapped_zero = asc::std::nullopt;
    if (wrapped_zero || wrapped_zero != asc::std::nullopt)
        return 10;
    return 0;
}

template <class EmptyType, class SomeType, class SameType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_optional_order(
    EmptyType& empty, SomeType& some, SameType& same)
{
    if (!ordered(empty, asc::std::nullopt, 0) || !ordered(asc::std::nullopt, empty, 0) ||
        !ordered(some, asc::std::nullopt, 1) || !ordered(asc::std::nullopt, some, -1) || !ordered(empty, some, -1) ||
        !ordered(some, same, 0) || !ordered(some, 3, -1) || !ordered(3, some, 1) || !ordered(-4, same, 0) ||
        !ordered(empty, -100, -1))
        return 1;
    return 0;
}

asc_stl_lib_api int check_optional_references()
{
    const asc::std::optional<short> small(static_cast<short>(-8));
    asc::std::optional<int> converted(small);
    converted = asc::std::nullopt;
    converted = small;
    if (converted.value_or(0) != -8 || &converted.emplace(6) != converted.operator->() || *converted != 6)
        return 3;
    int x = 11;
    asc::std::optional<int&> ref(x);
    *ref = -1;
    if (x != -1 || !static_cast<bool>(ref) || &*ref != &x || ref.operator->() != &x)
        return 4;
    ref = asc::std::nullopt;
    if (static_cast<bool>(ref) || ref.has_value())
        return 5;
    return 0;
}

asc_stl_lib_api int check_optional_lifetime(int seed)
{
    asc_stl_copy_test::counts calls;
    asc::std::optional<asc_stl_copy_test::payload> tracked(asc::std::in_place, calls, seed);
    if (!tracked || tracked->value != seed || calls.live != 1)
        return 6;
    tracked.reset();
    tracked.reset();
    if (tracked || calls.live != 0)
        return 7;
    tracked.emplace(calls, seed + 1);
    return tracked->value == seed + 1 && calls.live == 1 ? 0 : 8;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (int status = conversion_boundaries(seed))
        return 30 + status;
    if (int status = state_boundaries(seed))
        return 20 + status;
    if (const int failure = check_reference_conversion(seed))
        return failure;
    using asc::std::swap;
    static_assert(asc::std::is_same_v<asc::std::optional<int>::value_type, int>);
    static_assert(asc_stl_copy_test::check_traits<asc::std::optional>());
    asc::std::optional<int> empty(asc::std::nullopt);
    auto some = asc::std::make_optional(3 - seed);
    const asc::std::optional<int> same(-4);
    if (const int failure = check_optional_order(empty, some, same))
        return failure;
    swap(empty, some);
    if (!empty || *empty != -4 || some.has_value() ||
        asc::std::move(some).value_or(17) != 17 ||  // NOLINT(build/include_what_you_use)
        asc::std::hash<asc::std::optional<int>>{}(some) != 0 ||
        asc::std::hash<asc::std::optional<int>>{}(empty) != asc::std::hash<int>{}(-4))
        return 2;
    const asc::std::optional<const int> same_const{-4};
    if (asc::std::hash<asc::std::optional<const int>>{}(same_const) != asc::std::hash<int>{}(-4))
        return 18;
    asc::std::optional<int> vacancy;
    asc::std::swap(some, vacancy);
    if (some || vacancy)
        return 19;
    asc::std::swap(empty, empty);  // NOLINT(build/include_what_you_use)
    if (!empty || *empty != -4)
        return 20;
    if (const int failure = check_optional_references())
        return failure;
    return check_optional_lifetime(seed);
}

}  // namespace asc_stl_test_optional

#endif  // asc_stl_lib_guard_test_cases_asc_std_optional_device_checks_h
