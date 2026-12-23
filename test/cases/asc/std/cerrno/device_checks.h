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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cerrno_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cerrno_device_checks_h

#include <asc/std/cerrno>

namespace asc_stl_test_cerrno {

CANN_ASC_STL_API int check()
{
    static_assert(EDOM > 0 && EILSEQ > 0 && ERANGE > 0);
    static_assert(EDOM != EILSEQ && EDOM != ERANGE && EILSEQ != ERANGE);
#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
    static_assert(EDOM == 33);
    static_assert(EILSEQ == 84);
    static_assert(ERANGE == 34);
#endif
    return 0;
}

}  // namespace asc_stl_test_cerrno

#endif  // asc_stl_lib_guard_test_cases_asc_std_cerrno_device_checks_h
