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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstdint_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cstdint_simd_checks_h

#include <asc/std/cstdint>
#include <asc/std/cwctype>
#include <asc/std/limits>

namespace asc_stl_test_cstdint {
asc_stl_lib_api void check_integer_limits()
{
    namespace s = asc::std;
    static_assert(INT8_MIN == s::numeric_limits<s::int8_t>::lowest() &&
        INT8_MAX == s::numeric_limits<s::int8_t>::max() && UINT8_MAX == s::numeric_limits<s::uint8_t>::max());
    static_assert(INT16_MIN == s::numeric_limits<s::int16_t>::lowest() &&
        INT16_MAX == s::numeric_limits<s::int16_t>::max() && UINT16_MAX == s::numeric_limits<s::uint16_t>::max());
    static_assert(INT32_MIN == s::numeric_limits<s::int32_t>::lowest() &&
        INT32_MAX == s::numeric_limits<s::int32_t>::max() && UINT32_MAX == s::numeric_limits<s::uint32_t>::max());
    static_assert(INT64_MIN == s::numeric_limits<s::int64_t>::lowest() &&
        INT64_MAX == s::numeric_limits<s::int64_t>::max() && UINT64_MAX == s::numeric_limits<s::uint64_t>::max());
    static_assert(INT_FAST8_MIN == s::numeric_limits<s::int_fast8_t>::lowest() &&
        INT_FAST8_MAX == s::numeric_limits<s::int_fast8_t>::max() &&
        UINT_FAST8_MAX == s::numeric_limits<s::uint_fast8_t>::max());
    static_assert(INT_FAST16_MIN == s::numeric_limits<s::int_fast16_t>::lowest() &&
        INT_FAST16_MAX == s::numeric_limits<s::int_fast16_t>::max() &&
        UINT_FAST16_MAX == s::numeric_limits<s::uint_fast16_t>::max());
    static_assert(INT_FAST32_MIN == s::numeric_limits<s::int_fast32_t>::lowest() &&
        INT_FAST32_MAX == s::numeric_limits<s::int_fast32_t>::max() &&
        UINT_FAST32_MAX == s::numeric_limits<s::uint_fast32_t>::max());
    static_assert(INT_FAST64_MIN == s::numeric_limits<s::int_fast64_t>::lowest() &&
        INT_FAST64_MAX == s::numeric_limits<s::int_fast64_t>::max() &&
        UINT_FAST64_MAX == s::numeric_limits<s::uint_fast64_t>::max());
    static_assert(INT_LEAST8_MIN == s::numeric_limits<s::int_least8_t>::lowest() &&
        INT_LEAST8_MAX == s::numeric_limits<s::int_least8_t>::max() &&
        UINT_LEAST8_MAX == s::numeric_limits<s::uint_least8_t>::max());
    static_assert(INT_LEAST16_MIN == s::numeric_limits<s::int_least16_t>::lowest() &&
        INT_LEAST16_MAX == s::numeric_limits<s::int_least16_t>::max() &&
        UINT_LEAST16_MAX == s::numeric_limits<s::uint_least16_t>::max());
    static_assert(INT_LEAST32_MIN == s::numeric_limits<s::int_least32_t>::lowest() &&
        INT_LEAST32_MAX == s::numeric_limits<s::int_least32_t>::max() &&
        UINT_LEAST32_MAX == s::numeric_limits<s::uint_least32_t>::max());
    static_assert(INT_LEAST64_MIN == s::numeric_limits<s::int_least64_t>::lowest() &&
        INT_LEAST64_MAX == s::numeric_limits<s::int_least64_t>::max() &&
        UINT_LEAST64_MAX == s::numeric_limits<s::uint_least64_t>::max());
}

asc_stl_lib_api void check_integer_widths()
{
    namespace s = asc::std;
    static_assert(s::numeric_limits<s::int_fast8_t>::is_signed && !s::numeric_limits<s::uint_fast8_t>::is_signed &&
        s::numeric_limits<s::int_fast8_t>::digits >= 7 && s::numeric_limits<s::uint_fast8_t>::digits >= 8);
    static_assert(s::numeric_limits<s::int_fast16_t>::is_signed && !s::numeric_limits<s::uint_fast16_t>::is_signed &&
        s::numeric_limits<s::int_fast16_t>::digits >= 15 && s::numeric_limits<s::uint_fast16_t>::digits >= 16);
    static_assert(s::numeric_limits<s::int_fast32_t>::is_signed && !s::numeric_limits<s::uint_fast32_t>::is_signed &&
        s::numeric_limits<s::int_fast32_t>::digits >= 31 && s::numeric_limits<s::uint_fast32_t>::digits >= 32);
    static_assert(s::numeric_limits<s::int_fast64_t>::is_signed && !s::numeric_limits<s::uint_fast64_t>::is_signed &&
        s::numeric_limits<s::int_fast64_t>::digits >= 63 && s::numeric_limits<s::uint_fast64_t>::digits >= 64);
    static_assert(s::numeric_limits<s::int_least8_t>::is_signed && !s::numeric_limits<s::uint_least8_t>::is_signed &&
        s::numeric_limits<s::int_least8_t>::digits >= 7 && s::numeric_limits<s::uint_least8_t>::digits >= 8);
    static_assert(s::numeric_limits<s::int_least16_t>::is_signed && !s::numeric_limits<s::uint_least16_t>::is_signed &&
        s::numeric_limits<s::int_least16_t>::digits >= 15 && s::numeric_limits<s::uint_least16_t>::digits >= 16);
    static_assert(s::numeric_limits<s::int_least32_t>::is_signed && !s::numeric_limits<s::uint_least32_t>::is_signed &&
        s::numeric_limits<s::int_least32_t>::digits >= 31 && s::numeric_limits<s::uint_least32_t>::digits >= 32);
    static_assert(s::numeric_limits<s::int_least64_t>::is_signed && !s::numeric_limits<s::uint_least64_t>::is_signed &&
        s::numeric_limits<s::int_least64_t>::digits >= 63 && s::numeric_limits<s::uint_least64_t>::digits >= 64);
}

asc_stl_lib_api int check(int seed)
{
    namespace s = asc::std;
    check_integer_limits();
    check_integer_widths();
    static_assert(INT8_C(0) == 0 && INT8_C(1) == 1 && UINT8_C(0) == 0 && UINT8_C(1) == 1);
    static_assert(INT16_C(0) == 0 && INT16_C(1) == 1 && UINT16_C(0) == 0 && UINT16_C(1) == 1);
    static_assert(INT32_C(0) == 0 && INT32_C(1) == 1 && UINT32_C(0) == 0 && UINT32_C(1) == 1);
    static_assert(INT64_C(0) == 0 && INT64_C(1) == 1 && UINT64_C(0) == 0 && UINT64_C(1) == 1);
    static_assert(INTMAX_C(0) == 0 && INTMAX_C(1) == 1 && UINTMAX_C(0) == 0 && UINTMAX_C(1) == 1);
    static_assert(INT8_C(127) == INT8_MAX && UINT8_C(255) == UINT8_MAX);
    static_assert(INT16_C(32767) == INT16_MAX && UINT16_C(65535) == UINT16_MAX);
    static_assert(INT32_C(2147483647) == INT32_MAX && UINT32_C(4294967295) == UINT32_MAX);
    static_assert(INT64_C(9223372036854775807) == INT64_MAX && UINT64_C(18446744073709551615) == UINT64_MAX);
    static_assert(INTMAX_C(9223372036854775807) <= INTMAX_MAX && UINTMAX_C(18446744073709551615) <= UINTMAX_MAX);
    static_assert(
        INTPTR_MIN == s::numeric_limits<s::intptr_t>::lowest() && INTPTR_MAX == s::numeric_limits<s::intptr_t>::max());
    static_assert(UINTPTR_MAX == s::numeric_limits<s::uintptr_t>::max() &&
        INTMAX_MIN == s::numeric_limits<s::intmax_t>::lowest() && INTMAX_MAX == s::numeric_limits<s::intmax_t>::max() &&
        UINTMAX_MAX == s::numeric_limits<s::uintmax_t>::max());
    static_assert(SIG_ATOMIC_MIN < 0 && SIG_ATOMIC_MAX > 0 && SIG_ATOMIC_MIN == -SIG_ATOMIC_MAX - 1);
    static_assert(WCHAR_MIN == s::numeric_limits<wchar_t>::lowest() && WCHAR_MAX == s::numeric_limits<wchar_t>::max());
    static_assert(
        WINT_MIN == s::numeric_limits<s::wint_t>::lowest() && WINT_MAX == s::numeric_limits<s::wint_t>::max());
    const s::int8_t mixed = static_cast<s::int8_t>(seed - 8);
    return static_cast<s::uint8_t>(mixed) == UINT8_MAX ? 0 : 1;
}
}  // namespace asc_stl_test_cstdint

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstdint_simd_checks_h
