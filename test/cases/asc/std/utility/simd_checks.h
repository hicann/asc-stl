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

#ifndef asc_stl_lib_guard_test_cases_asc_std_utility_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_utility_simd_checks_h

#include <asc/std/utility>

namespace asc_stl_test_utility {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    int value = seed;
    s::swap(value, value);
    int peer = -seed;
    s::swap(value, peer);
    if (value != -seed || peer != seed)
        return 1;
    int first[2][1] = {{seed}, {0}}, second[2][1] = {{-seed}, {1}};
    s::swap(first, second);
    return first[0][0] == -seed && first[1][0] == 1 && second[0][0] == seed && second[1][0] == 0 ? 0 : 2;
}
}  // namespace asc_stl_test_utility

#endif  // asc_stl_lib_guard_test_cases_asc_std_utility_simd_checks_h
