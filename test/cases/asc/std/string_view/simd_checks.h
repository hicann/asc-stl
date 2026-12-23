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

#ifndef asc_stl_lib_guard_test_cases_asc_std_string_view_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_string_view_simd_checks_h

#include <asc/std/string_view>
#include <asc/std/ranges>

namespace asc_stl_test_string_view {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    namespace r = s::ranges;
    static_assert(r::enable_borrowed_range<s::string_view> && r::enable_borrowed_range<s::u16string_view> &&
        !r::enable_borrowed_range<int>);
    static_assert(r::enable_view<s::string_view> && r::enable_view<s::u16string_view> && !r::enable_view<int>);
    const char storage[] = {static_cast<char>('a' + seed), 'z'};
    const char* iter = r::begin(s::string_view(storage, 2));
    const s::string_view empty(storage, 0);
    return iter == storage && *iter == storage[0] && empty.begin() == empty.end() ? 0 : 1;
}
}  // namespace asc_stl_test_string_view

#endif  // asc_stl_lib_guard_test_cases_asc_std_string_view_simd_checks_h
