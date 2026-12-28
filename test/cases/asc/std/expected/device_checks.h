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

#ifndef asc_stl_lib_guard_test_cases_asc_std_expected_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_expected_device_checks_h

#include <asc/std/expected>
#include <asc/std/type_traits>
#include "support/state_boundaries.h"
#include "../../../../support/vocabulary_copy_test.h"

namespace asc_stl_test_expected {

using result = asc::std::expected<int, short>;

template <class T>
using same_value_and_error = asc::std::expected<T, T>;

struct plus_one {
    asc_stl_lib_api int operator()(int x) const
    {
        return x + 1;
    }
};
struct next {
    asc_stl_lib_api result operator()(int x) const
    {
        return result(x + 5);
    }
};
struct recover {
    asc_stl_lib_api result operator()(short x) const
    {
        return result(2 * x);
    }
};

template <class Item>
asc_stl_lib_api bool monads(Item&& item, bool good)
{
    using asc::std::forward;
    auto mapped = forward<Item>(item).transform(plus_one{});
    auto changed = forward<Item>(item).transform_error(plus_one{});
    auto chained = forward<Item>(item).and_then(next{});
    auto fallback = forward<Item>(item).or_else(recover{});
    if (good)
        return mapped == 8 && changed == 7 && chained == 12 && fallback == 7;
    return !mapped && mapped.error() == -3 && !changed && changed.error() == -2 && !chained && chained.error() == -3 &&
        fallback == -6;
}

struct dispatch_probe {
    int tag;

    asc_stl_lib_api explicit dispatch_probe(int input) noexcept : tag(input)
    {}
    asc_stl_lib_api dispatch_probe(const dispatch_probe&) noexcept : tag(1)
    {}
    asc_stl_lib_api dispatch_probe(const dispatch_probe&&) noexcept : tag(2)
    {}
    friend asc_stl_lib_api void swap(dispatch_probe& left, dispatch_probe& right) noexcept
    {
        const int old = left.tag;
        left.tag = right.tag;
        right.tag = old;
    }
};

struct recover_probe {
    asc_stl_lib_api asc::std::expected<dispatch_probe, int> operator()(int code) const noexcept
    {
        return asc::std::expected<dispatch_probe, int>(asc::std::in_place, code);
    }
};

asc_stl_lib_api bool check_dispatch(int seed)
{
    namespace s = asc::std;
    const result zero(seed - 7);
    const result failed(s::unexpect, -3);
    s::expected<bool, long> flag(zero);
    if (!flag || *flag)
        return false;
    flag = failed;
    if (flag || flag.error() != -3)
        return false;
    flag = result(seed);
    if (!flag || !*flag)
        return false;
    using tracked = s::expected<dispatch_probe, int>;
    const tracked fixed(s::in_place, seed);
    if (s::move(fixed).or_else(recover_probe{})->tag != 2 || s::move(fixed).transform_error(plus_one{})->tag != 2)
        return false;
    tracked left(s::in_place, seed), right(s::in_place, 3);
    left.swap(right);
    s::unexpected<dispatch_probe> a(seed), b(3);
    a.swap(b);
    return left->tag == 3 && right->tag == seed && a.error().tag == 3 && b.error().tag == seed;
}

asc_stl_lib_api int check_expected_lifetime(int seed, short zero)
{
    asc_stl_copy_test::counts value_lifetime, error_lifetime;
    using tracked = asc::std::expected<asc_stl_copy_test::payload, asc_stl_copy_test::payload>;
    {
        const tracked live_value(asc::std::in_place, value_lifetime, seed);
        {
            const tracked live_error(asc::std::unexpect, error_lifetime, zero);
            if (!live_value || live_error || value_lifetime.live != 1 || error_lifetime.live != 1)
                return 30;
        }
        if (value_lifetime.live != 1 || error_lifetime.live != 0)
            return 31;
    }
    if (value_lifetime.live != 0 || error_lifetime.live != 0)
        return 32;
    return 0;
}

template <class FixedValueType, class ErrorType, class FixedErrorType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_expected_monads(
    result& value, FixedValueType& fixed_value, ErrorType& error, FixedErrorType& fixed_error)
{
    if (!monads(value, true) || !monads(error, false) || !monads(fixed_value, true) || !monads(fixed_error, false) ||
        !monads(asc::std::move(value), true) || !monads(asc::std::move(error), false) ||
        !monads(asc::std::move(fixed_value), true) || !monads(asc::std::move(fixed_error), false))
        return 1;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (!check_dispatch(seed))
        return 33;
    const short zero = static_cast<short>(seed - 7);
    if (int status = state_boundaries::observers(zero))
        return 10 + status;
    if (int status = state_boundaries::callbacks(zero))
        return 20 + status;
    if (const int failure = check_expected_lifetime(seed, zero))
        return failure;
    using asc::std::swap;
    static_assert(asc::std::is_same_v<result::value_type, int> && asc::std::is_same_v<result::error_type, short>);
    static_assert(asc_stl_copy_test::check_traits<same_value_and_error>());
    constexpr asc::std::unexpect_t unexpect_tag{};
    result value(asc::std::in_place, seed), error(unexpect_tag, -3);
    const result fixed_value = value, fixed_error = error;
    if (const int failure = check_expected_monads(value, fixed_value, error, fixed_error))
        return failure;
    asc::std::unexpected<short> one(static_cast<short>(-3));
#if asc_stl_lib_detail_device_compilation()
    asc::std::unexpected<short> two(static_cast<short>(4));
#else
    asc::std::unexpected<short> two(asc::std::in_place, static_cast<short>(4));
#endif
    swap(one, two);  // NOLINT(build/include_what_you_use)
    if (one.error() != 4 || two != asc::std::unexpected<int>(-3) || error != two || value == two)
        return 2;
    value.swap(error);
    if (value.has_value() || value.error_or(0) != -3 || value.value_or(18) != 18 || !error || *error != 7 ||
        error.error_or(9) != 9)
        return 3;
    error = two;
    value = 14;
    if (error != two || *value != 14)
        return 4;
    int& emplaced = error.emplace(8);
    if (&emplaced != error.operator->() || *error != 8)
        return 4;
    return 0;
}

}  // namespace asc_stl_test_expected

#endif  // asc_stl_lib_guard_test_cases_asc_std_expected_device_checks_h
