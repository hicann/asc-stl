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

#ifndef asc_stl_lib_guard_test_cases_asc_std_complex_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_complex_simd_checks_h

#include <asc/std/complex>

namespace asc_stl_test_complex {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = ::asc::std;
    using value = s::complex<float>;
    const float real = static_cast<float>(seed);
    const value input(real, 2.0F);
    const value product = input * value(3.0F, -4.0F);
    if (product.real() != 3.0F * real + 8.0F || product.imag() != 6.0F - 4.0F * real)
        return 1;
    const auto divided = input / value(2.0F, 0.0F);
    if (divided.real() != real * 0.5F || divided.imag() != 1.0F)
        return 2;
    return s::conj(input) == value(real, -2.0F) && s::norm(input) == real * real + 4.0F ? 0 : 3;
}
}  // namespace asc_stl_test_complex

#endif  // asc_stl_lib_guard_test_cases_asc_std_complex_simd_checks_h
