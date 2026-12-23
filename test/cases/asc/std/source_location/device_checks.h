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

#ifndef asc_stl_lib_guard_test_cases_asc_std_source_location_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_source_location_device_checks_h

#include <asc/std/source_location>
#include <asc/std/type_traits>

namespace asc_stl_test_source_location {

CANN_ASC_STL_API int check()
{
    using location = asc::std::source_location;
    constexpr location default_site{};
    static_assert(default_site.line() == 0 && default_site.column() == 0);
    constexpr auto explicit_site = location::current(nullptr, nullptr, 65535U, 23U);
    static_assert(explicit_site.line() == 65535U && explicit_site.column() == 23U);
    constexpr auto largest = static_cast<asc::std::uint_least32_t>(-1);
    constexpr auto maximum_site = location::current(nullptr, nullptr, largest, largest);
    static_assert(maximum_site.line() == largest && maximum_site.column() == largest);
    static_assert(asc::std::is_trivially_destructible_v<location>);
    constexpr unsigned line = __LINE__ + 1;
    constexpr auto captured = location::current();
    if (captured.line() != line || explicit_site.file_name() != nullptr || explicit_site.function_name() != nullptr)
        return 1;
    const auto copy = captured;
    return copy.line() == captured.line() && copy.column() == captured.column() ? 0 : 2;
}

}  // namespace asc_stl_test_source_location

#endif  // asc_stl_lib_guard_test_cases_asc_std_source_location_device_checks_h
