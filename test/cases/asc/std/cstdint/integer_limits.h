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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstdint_integer_limits_h
#define asc_stl_lib_guard_test_cases_asc_std_cstdint_integer_limits_h

#include <asc/std/cstdint>
#include <asc/std/limits>
#include <asc/std/type_traits>

namespace asc_stl_test_cstdint {
template <class Signed, class Unsigned, unsigned Bits>
constexpr bool integer_model()
{
    return asc::std::is_integral_v<Signed> && asc::std::is_integral_v<Unsigned> &&
        asc::std::numeric_limits<Signed>::is_signed && !asc::std::numeric_limits<Unsigned>::is_signed &&
        asc::std::numeric_limits<Signed>::digits + 1 >= static_cast<int>(Bits) &&
        asc::std::numeric_limits<Unsigned>::digits >= static_cast<int>(Bits);
}

#define asc_stl_lib_test_check_integer_limits(width, suffix, macro_suffix)                                   \
    static_assert(integer_model<asc::std::int##suffix##_t, asc::std::uint##suffix##_t, width>());            \
    static_assert(INT##macro_suffix##_MIN == asc::std::numeric_limits<asc::std::int##suffix##_t>::lowest()); \
    static_assert(INT##macro_suffix##_MAX == asc::std::numeric_limits<asc::std::int##suffix##_t>::max());    \
    static_assert(UINT##macro_suffix##_MAX == asc::std::numeric_limits<asc::std::uint##suffix##_t>::max())
#define asc_stl_lib_test_check_integer_width(bits)                           \
    asc_stl_lib_test_check_integer_limits(bits, bits, bits);                 \
    asc_stl_lib_test_check_integer_limits(bits, _least##bits, _LEAST##bits); \
    asc_stl_lib_test_check_integer_limits(bits, _fast##bits, _FAST##bits);   \
    static_assert(INT##bits##_C(12) == 12 && UINT##bits##_C(12) == 12)
asc_stl_lib_test_check_integer_width(8);
asc_stl_lib_test_check_integer_width(16);
asc_stl_lib_test_check_integer_width(32);
asc_stl_lib_test_check_integer_width(64);
asc_stl_lib_test_check_integer_limits(64, max, MAX);
asc_stl_lib_test_check_integer_limits(sizeof(void*) * __CHAR_BIT__, ptr, PTR);
static_assert(INTMAX_C(12345) == 12345 && UINTMAX_C(12345) == 12345);
#undef asc_stl_lib_test_check_integer_width
#undef asc_stl_lib_test_check_integer_limits
}  // namespace asc_stl_test_cstdint

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstdint_integer_limits_h
