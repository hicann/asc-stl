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

#ifndef asc_stl_lib_guard_test_cases_asc_std_expected_support_state_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_expected_support_state_boundaries_h

#include <asc/std/expected>
#include <asc/std/type_traits>
#include <asc/std/utility>

namespace asc_stl_test_expected::state_boundaries {
namespace s = ::asc::std;
using result = s::expected<int, short>;

struct counted_value {
    int* calls;
    asc_stl_lib_api int operator()(int input) const
    {
        ++*calls;
        return input - 1;
    }
};

struct counted_next {
    int* calls;
    asc_stl_lib_api result operator()(int input) const
    {
        ++*calls;
        return result(s::unexpect, static_cast<short>(input - 1));
    }
};

template <class ZeroType, class FixedErrorType, class WritableType, class FailedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_fallback_values(
    ZeroType& zero, FixedErrorType& fixed_error, WritableType& writable, FailedType& failed, short input)
{
    const short fallback = -8;
    if (zero.value_or(fallback) != 0 || fixed_error.value_or(fallback) != -8 ||
        s::move(writable).value_or(fallback) != 9 || s::move(failed).value_or(fallback) != -8)
        return 5;
    if (zero.error_or(fallback) != -8 || fixed_error.error_or(fallback) != input ||
        s::move(writable).error_or(fallback) != -8 || s::move(failed).error_or(fallback) != 4)
        return 6;
    return 0;
}

asc_stl_lib_api int observers(short input)
{
    static_assert(s::is_same_v<s::expected<const int, short>::value_type, const int>);
    static_assert(s::is_same_v<result::error_type, s::unexpected<short>::error_type>);
    static_assert(s::is_default_constructible_v<s::unexpect_t> && !s::is_constructible_v<s::unexpect_t, int>);
    static_assert(!s::is_default_constructible_v<s::unexpected<short>>);
    constexpr s::unexpect_t tag{};
    const result zero;
    result failed(tag, input);
    if (!zero.has_value() || !static_cast<bool>(zero) || *zero != 0 || failed.has_value() ||
        static_cast<bool>(failed) || failed.error() != input)
        return 1;
    result writable = zero;
    static_assert(s::is_same_v<decltype(*s::move(writable)), int&&>);
    static_assert(s::is_same_v<decltype(*s::move(zero)), const int&&>);
    if (writable.operator->() != &*writable || zero.operator->() != &*zero)
        return 2;
    *writable = 9;
    if (*s::move(writable) != 9 || *s::move(zero) != 0)
        return 3;

    const s::unexpected<short> original(input);
    s::unexpected<short> copied(original);
    copied.error() = -3;
    static_assert(s::is_same_v<decltype(s::move(copied).error()), short&&>);
    static_assert(s::is_same_v<decltype(s::move(original).error()), const short&&>);
    const result fixed_error(original);
    static_assert(s::is_same_v<decltype(s::move(failed).error()), short&&>);
    static_assert(s::is_same_v<decltype(s::move(fixed_error).error()), const short&&>);
    failed.error() = 4;
    if (s::move(copied).error() != -3 || s::move(original).error() != input || s::move(failed).error() != 4 ||
        s::move(fixed_error).error() != input)
        return 4;
    return check_fallback_values(zero, fixed_error, writable, failed, input);
}

asc_stl_lib_api int callbacks(short input)
{
    int calls = 0;
    const result zero(0), failed(s::unexpect, input);
    const auto still_failed = failed.and_then(counted_next{&calls});
    const auto unchanged = failed.transform(counted_value{&calls});
    if (calls != 0 || still_failed || still_failed.error() != input || unchanged || unchanged.error() != input)
        return 1;
    const auto next = zero.and_then(counted_next{&calls});
    if (calls != 1 || next || next.error() != -1)
        return 2;
    const auto mapped = zero.transform(counted_value{&calls});
    if (calls != 2 || !mapped || *mapped != -1)
        return 3;
    const auto good = zero.or_else(counted_next{&calls});
    const auto same = zero.transform_error(counted_value{&calls});
    if (calls != 2 || !good || *good != 0 || !same || *same != 0)
        return 4;
    const auto second_failure = failed.or_else(counted_next{&calls});
    if (calls != 3 || second_failure || second_failure.error() != input - 1)
        return 5;
    const auto different = failed.transform_error(counted_value{&calls});
    return calls != 4 || different || different.error() != input - 1;
}

}  // namespace asc_stl_test_expected::state_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_expected_support_state_boundaries_h
