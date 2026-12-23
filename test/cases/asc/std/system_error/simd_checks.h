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

#ifndef asc_stl_lib_guard_test_cases_asc_std_system_error_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_system_error_simd_checks_h

#include <asc/std/system_error>

namespace asc_stl_test_system_error {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using code = s::errc;
    static_assert(static_cast<int>(code{}) == 0 && static_cast<int>(code::invalid_argument) == 22 &&
        static_cast<int>(code::result_out_of_range) == 34 && static_cast<int>(code::value_too_large) == 75);
    const auto unknown = static_cast<code>(seed);
    return unknown != code{} && unknown != code::invalid_argument && unknown != code::result_out_of_range &&
            unknown != code::value_too_large ?
        0 :
        1;
}
}  // namespace asc_stl_test_system_error

#endif  // asc_stl_lib_guard_test_cases_asc_std_system_error_simd_checks_h
