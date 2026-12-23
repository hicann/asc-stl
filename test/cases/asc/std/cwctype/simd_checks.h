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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cwctype_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cwctype_simd_checks_h

#include <asc/std/cwctype>

namespace asc_stl_test_cwctype {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    const s::wint_t eof = WEOF;
    const s::wint_t upper = static_cast<s::wint_t>(L'A');
    return eof != upper && !s::iswalpha(eof) && s::towupper(eof) == eof &&
            s::towlower(upper) == static_cast<s::wint_t>(L'a') ?
        0 :
        1;
}
}  // namespace asc_stl_test_cwctype

#endif  // asc_stl_lib_guard_test_cases_asc_std_cwctype_simd_checks_h
