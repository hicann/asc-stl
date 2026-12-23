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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cassert_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cassert_device_checks_h

#include <asc/std/cassert>

// This test translation unit also checks that re-inclusion honors changes to NDEBUG.
#pragma push_macro("NDEBUG")
#undef NDEBUG
#define NDEBUG
#include <asc/std/cassert>  // NOLINT(build/include)
namespace asc_stl_test_cassert {
CANN_ASC_STL_API int disabled_count()
{
    int count = 0;
    assert(++count == 1);
    return count;
}
}  // namespace asc_stl_test_cassert

#undef NDEBUG
#include <asc/std/cassert>  // NOLINT(build/include)
namespace asc_stl_test_cassert {
CANN_ASC_STL_API int enabled_count()
{
    int count = 0;
    assert(++count == 1);
    return count;
}
}  // namespace asc_stl_test_cassert

#pragma pop_macro("NDEBUG")
#include <asc/std/cassert>  // NOLINT(build/include)
namespace asc_stl_test_cassert {

CANN_ASC_STL_API int check(int seed = 7)
{
    int count = 0;
    assert((++count, seed >= 0));
    (void)seed;
    if (disabled_count() != 0 || enabled_count() != 1)
        return 2;
#ifdef NDEBUG
    return count != 0;
#else
    return count != 1;
#endif
}

}  // namespace asc_stl_test_cassert

#endif  // asc_stl_lib_guard_test_cases_asc_std_cassert_device_checks_h
