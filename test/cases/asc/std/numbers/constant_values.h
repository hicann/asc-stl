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

#ifndef asc_stl_lib_guard_test_cases_asc_std_numbers_constant_values_h
#define asc_stl_lib_guard_test_cases_asc_std_numbers_constant_values_h

#include <asc/std/numbers>

// Decimal references carry enough significant digits to round to the target binary formats.
#define asc_stl_lib_test_check_constant(name, decimal)                                \
    static_assert(asc::std::numbers::name == static_cast<double>(decimal));           \
    static_assert(asc::std::numbers::name##_v<float> == static_cast<float>(decimal)); \
    static_assert(asc::std::name##_v<float> == static_cast<float>(decimal));          \
    static_assert(asc::std::numbers::name != static_cast<double>(asc::std::name##_v<float>))

asc_stl_lib_test_check_constant(e, 2.71828182845904523536L);
asc_stl_lib_test_check_constant(log2e, 1.44269504088896340736L);
asc_stl_lib_test_check_constant(log10e, 0.43429448190325182765L);
asc_stl_lib_test_check_constant(pi, 3.14159265358979323846L);
asc_stl_lib_test_check_constant(inv_pi, 0.31830988618379067154L);
asc_stl_lib_test_check_constant(inv_sqrtpi, 0.56418958354775628695L);
asc_stl_lib_test_check_constant(ln2, 0.69314718055994530942L);
asc_stl_lib_test_check_constant(ln10, 2.30258509299404568402L);
asc_stl_lib_test_check_constant(sqrt2, 1.41421356237309504880L);
asc_stl_lib_test_check_constant(sqrt3, 1.73205080756887729353L);
asc_stl_lib_test_check_constant(inv_sqrt3, 0.57735026918962576451L);
asc_stl_lib_test_check_constant(egamma, 0.57721566490153286061L);
asc_stl_lib_test_check_constant(phi, 1.61803398874989484820L);

#undef asc_stl_lib_test_check_constant
#endif  // asc_stl_lib_guard_test_cases_asc_std_numbers_constant_values_h
