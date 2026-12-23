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

#ifndef asc_stl_lib_guard_test_cases_asc_std_limits_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_limits_simd_checks_h

#include <asc/std/limits>

namespace asc_stl_test_limits {
CANN_ASC_STL_API int check([[maybe_unused]] int seed)
{
    namespace s = asc::std;
    static_assert(s::denorm_indeterminate == -1 && s::denorm_absent == 0 && s::denorm_present == 1);
    static_assert(s::round_indeterminate == -1 && s::round_toward_zero == 0 && s::round_to_nearest == 1 &&
        s::round_toward_infinity == 2 && s::round_toward_neg_infinity == 3);
    return s::numeric_limits<int>::has_denorm == s::denorm_absent &&
            s::numeric_limits<float>::round_style == s::round_to_nearest ?
        0 :
        1;
}
}  // namespace asc_stl_test_limits

#endif  // asc_stl_lib_guard_test_cases_asc_std_limits_simd_checks_h
