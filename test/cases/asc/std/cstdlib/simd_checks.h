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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstdlib_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cstdlib_simd_checks_h

#include <asc/std/cstdlib>
#include <asc/std/limits>

namespace asc_stl_test_cstdlib {
inline constexpr bool wide_abs = asc::std::abs(-0.5) == 0.5;
inline constexpr bool wide_fabs = asc::std::fabs(-0.5) == 0.5;
#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
static_assert(asc::std::abs(-0.5L) == 0.5L && asc::std::fabs(-0.5L) == 0.5L && asc::std::fabsl(-0.5L) == 0.5L);
#endif
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    const int low = s::numeric_limits<int>::lowest() + 1;
    if (s::abs(low) != s::numeric_limits<int>::max() || s::abs(-static_cast<long>(seed)) != seed ||
        s::abs(-static_cast<long long>(seed)) != seed || s::abs(-0.5F) != 0.5F || !wide_abs)
        return 1;
    return s::fabs(-0.0F) == 0.0F && s::fabsf(-static_cast<float>(seed)) == seed && wide_fabs ? 0 : 2;
}
}  // namespace asc_stl_test_cstdlib

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstdlib_simd_checks_h
