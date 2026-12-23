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

#ifndef asc_stl_lib_guard_test_cases_asc_std_source_location_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_source_location_simd_checks_h

#include <asc/std/source_location>

namespace asc_stl_test_source_location {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using loc = s::source_location;
    const auto maximum = static_cast<s::uint_least32_t>(-1);
    const loc empty{};
    loc assigned = loc::current(nullptr, nullptr, maximum, maximum);
    if (&(assigned = empty) != &assigned || assigned.line() != 0 || assigned.column() != 0)
        return 1;
    if (&(assigned = loc::current(nullptr, nullptr, maximum, static_cast<unsigned>(seed))) != &assigned ||
        assigned.line() != maximum || assigned.column() != static_cast<unsigned>(seed))
        return 2;
    return assigned.file_name() == nullptr && assigned.function_name() == nullptr ? 0 : 3;
}
}  // namespace asc_stl_test_source_location

#endif  // asc_stl_lib_guard_test_cases_asc_std_source_location_simd_checks_h
