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

#ifndef asc_stl_lib_guard_test_cases_asc_std_optional_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_optional_simd_checks_h

#include <asc/std/optional>
#include <asc/std/type_traits>

namespace asc_stl_test_optional {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    static_assert(
        !s::is_default_constructible_v<s::nullopt_t> && s::is_same_v<decltype(s::nullopt), const s::nullopt_t>);
    s::optional<int> value(seed);
    value = s::nullopt;
    value = s::nullopt;
    return value.has_value() ? 1 : 0;
}
}  // namespace asc_stl_test_optional

#endif  // asc_stl_lib_guard_test_cases_asc_std_optional_simd_checks_h
