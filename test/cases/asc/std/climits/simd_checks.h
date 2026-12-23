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

#ifndef asc_stl_lib_guard_test_cases_asc_std_climits_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_climits_simd_checks_h

#include <asc/std/climits>
#include <asc/std/limits>

namespace asc_stl_test_climits {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    static_assert(CHAR_MAX == s::numeric_limits<char>::max());
    static_assert(CHAR_MIN == s::numeric_limits<char>::lowest());
    static_assert(INT_MAX == s::numeric_limits<int>::max());
    static_assert(INT_MIN == s::numeric_limits<int>::lowest());
    static_assert(LLONG_MAX == s::numeric_limits<long long>::max());
    static_assert(LLONG_MIN == s::numeric_limits<long long>::lowest());
    static_assert(LONG_MAX == s::numeric_limits<long>::max());
    static_assert(LONG_MIN == s::numeric_limits<long>::lowest());
    static_assert(MB_LEN_MAX >= 1);
    static_assert(SCHAR_MAX == s::numeric_limits<signed char>::max());
    static_assert(SCHAR_MIN == s::numeric_limits<signed char>::lowest());
    static_assert(SHRT_MAX == s::numeric_limits<short>::max());
    static_assert(SHRT_MIN == s::numeric_limits<short>::lowest());
    char encoded[MB_LEN_MAX]{};
    encoded[0] = 'L';
    encoded[MB_LEN_MAX - 1] = 'R';
    return sizeof(encoded) == MB_LEN_MAX && encoded[MB_LEN_MAX - 1] == 'R' ? 0 : 1;
}
}  // namespace asc_stl_test_climits

#endif  // asc_stl_lib_guard_test_cases_asc_std_climits_simd_checks_h
