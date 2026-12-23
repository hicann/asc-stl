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

#ifndef asc_stl_lib_guard_test_cases_asc_std_climits_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_climits_device_checks_h

#include <asc/std/climits>
#include <asc/std/limits>

namespace asc_stl_test_climits {

template <class T>
CANN_ASC_STL_API bool wraps_at(T maximum, unsigned offset)
{
    const T edge = static_cast<T>(maximum - offset);
    return static_cast<T>(edge + offset) == maximum && static_cast<T>(edge + offset + 1U) == 0;
}

CANN_ASC_STL_API int check(int seed = 7)
{
    static_assert(UINT_MAX == asc::std::numeric_limits<unsigned int>::max());
    static_assert(ULLONG_MAX == asc::std::numeric_limits<unsigned long long>::max());
    static_assert(ULONG_MAX == asc::std::numeric_limits<unsigned long>::max());
    static_assert(USHRT_MAX == asc::std::numeric_limits<unsigned short>::max());
    const unsigned offset = static_cast<unsigned>(seed) & 7U;
    return wraps_at<unsigned int>(UINT_MAX, offset) && wraps_at<unsigned long long>(ULLONG_MAX, offset) &&
            wraps_at<unsigned long>(ULONG_MAX, offset) && wraps_at<unsigned short>(USHRT_MAX, offset) ?
        0 :
        1;
}

}  // namespace asc_stl_test_climits

#endif  // asc_stl_lib_guard_test_cases_asc_std_climits_device_checks_h
