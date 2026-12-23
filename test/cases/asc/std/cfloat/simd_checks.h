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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cfloat_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cfloat_simd_checks_h

#include <asc/std/cfloat>
#include <asc/std/limits>

namespace asc_stl_test_cfloat {
inline constexpr bool dbl_epsilon_matches =
    DBL_EPSILON == asc::std::numeric_limits<double>::epsilon() && DBL_EPSILON > 0;
inline constexpr bool dbl_max_matches = DBL_MAX == asc::std::numeric_limits<double>::max() && DBL_MAX > 1;
inline constexpr bool dbl_min_matches = DBL_MIN == asc::std::numeric_limits<double>::min() && DBL_MIN > 0;
inline constexpr bool dbl_true_min_matches =
    DBL_TRUE_MIN == asc::std::numeric_limits<double>::denorm_min() && DBL_TRUE_MIN > 0;
inline constexpr bool ordered_limits = DBL_TRUE_MIN < DBL_MIN && DBL_MIN < DBL_EPSILON && DBL_EPSILON < 1.0 &&
    FLT_EPSILON > DBL_EPSILON&& FLT_MAX < DBL_MAX;

using long_limits = asc::std::numeric_limits<long double>;
inline constexpr bool long_epsilon_matches = LDBL_EPSILON == long_limits::epsilon() && LDBL_EPSILON > 0;
inline constexpr bool long_max_matches = LDBL_MAX == long_limits::max() && LDBL_MAX > 1;
inline constexpr bool long_min_matches = LDBL_MIN == long_limits::min() && LDBL_MIN > 0;
inline constexpr bool long_true_min_matches = LDBL_TRUE_MIN == long_limits::denorm_min() && LDBL_TRUE_MIN < LDBL_MIN;

CANN_ASC_STL_API int check(int seed)
{
    (void)seed;
    using wide = asc::std::numeric_limits<double>;
    using narrow = asc::std::numeric_limits<float>;
    static_assert(DBL_DECIMAL_DIG == wide::max_digits10 && DBL_DECIMAL_DIG > 0);
    static_assert(DBL_DIG == wide::digits10 && DBL_DIG > 0);
    static_assert(dbl_epsilon_matches);
    static_assert(DBL_HAS_SUBNORM == wide::has_denorm && DBL_HAS_SUBNORM == 1);
    static_assert(DBL_MANT_DIG == wide::digits && DBL_MANT_DIG > 0);
    static_assert(dbl_max_matches);
    static_assert(DBL_MAX_10_EXP == wide::max_exponent10 && DBL_MAX_10_EXP > 0);
    static_assert(DBL_MAX_EXP == wide::max_exponent && DBL_MAX_EXP > 0);
    static_assert(dbl_min_matches);
    static_assert(DBL_MIN_10_EXP == wide::min_exponent10 && DBL_MIN_10_EXP < 0);
    static_assert(DBL_MIN_EXP == wide::min_exponent && DBL_MIN_EXP < 0);
    static_assert(dbl_true_min_matches);
    static_assert(FLT_DECIMAL_DIG == narrow::max_digits10 && FLT_DECIMAL_DIG > 0);
    static_assert(FLT_DIG == narrow::digits10 && FLT_DIG > 0);
    static_assert(FLT_EPSILON == narrow::epsilon() && FLT_EPSILON > 0);
    static_assert(FLT_HAS_SUBNORM == narrow::has_denorm && FLT_HAS_SUBNORM == 1);
    static_assert(FLT_MANT_DIG == narrow::digits && FLT_MANT_DIG > 0);
    static_assert(FLT_MAX == narrow::max() && FLT_MAX > 1);
    static_assert(FLT_MAX_10_EXP == narrow::max_exponent10 && FLT_MAX_10_EXP > 0);
    static_assert(FLT_MAX_EXP == narrow::max_exponent && FLT_MAX_EXP > 0);
    static_assert(FLT_MIN == narrow::min() && FLT_MIN > 0 && FLT_MIN < 1);
    static_assert(FLT_MIN_10_EXP == narrow::min_exponent10 && FLT_MIN_10_EXP < 0);
    static_assert(FLT_MIN_EXP == narrow::min_exponent && FLT_MIN_EXP < 0);
    static_assert(FLT_RADIX == narrow::radix && FLT_RADIX == 2);
    static_assert(FLT_TRUE_MIN == narrow::denorm_min() && FLT_TRUE_MIN > 0 && FLT_TRUE_MIN < FLT_MIN);
    static_assert(LDBL_DECIMAL_DIG == long_limits::max_digits10 && LDBL_DECIMAL_DIG >= LDBL_DIG);
    static_assert(LDBL_DIG == long_limits::digits10 && LDBL_DIG > 0);
    static_assert(LDBL_HAS_SUBNORM == long_limits::has_denorm && LDBL_HAS_SUBNORM == 1);
    static_assert(LDBL_MANT_DIG == long_limits::digits && LDBL_MANT_DIG > 0);
    static_assert(LDBL_MAX_10_EXP == long_limits::max_exponent10 && LDBL_MAX_10_EXP > 0);
    static_assert(LDBL_MAX_EXP == long_limits::max_exponent && LDBL_MAX_EXP > 0);
    static_assert(LDBL_MIN_10_EXP == long_limits::min_exponent10 && LDBL_MIN_10_EXP < 0);
    static_assert(LDBL_MIN_EXP == long_limits::min_exponent && LDBL_MIN_EXP < 0);
    static_assert(long_epsilon_matches);
    static_assert(long_max_matches);
    static_assert(long_min_matches);
    static_assert(long_true_min_matches);
    if (FLT_ROUNDS != 1)
        return 2;
    return ordered_limits ? 0 : 1;
}
}  // namespace asc_stl_test_cfloat

#endif  // asc_stl_lib_guard_test_cases_asc_std_cfloat_simd_checks_h
