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

#ifndef asc_stl_lib_guard_test_cases_asc_std_string_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_string_simd_checks_h

#include <asc/std/string>
#include <asc/std/type_traits>
#include <asc/memory>

namespace asc_stl_test_string {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using traits = s::arena_char_traits<char>;
    const char zero[] = {'\0'};
    char letters[] = {'L', 'a', 'b', 'c', 'R'};
    char buffer[] = {'X', '?', '?', '?', 'Y'};
    if (traits::copy(buffer + 1, letters + 1, 0) != buffer + 1 || buffer[1] != '?' ||
        traits::find(letters + 1, 0, 'a') != nullptr || traits::compare(buffer, letters, 0) != 0)
        return 2;
    traits::assign(buffer[1], 'a');
    if (traits::assign(buffer + 2, 2, 'b') != buffer + 2 || traits::move(buffer + 2, buffer + 1, 2) != buffer + 2 ||
        buffer[0] != 'X' || buffer[2] != 'a' || buffer[3] != 'b' || buffer[4] != 'Y')
        return 3;
    if (traits::move(buffer + 1, buffer + 2, 2) != buffer + 1 || buffer[1] != 'a' || buffer[2] != 'b' ||
        traits::find(buffer + 1, 2, 'z') != nullptr ||
        !traits::eq(traits::to_char_type(traits::to_int_type('b')), 'b') ||
        traits::eq_int_type(traits::to_int_type('a'), traits::to_int_type('b')) || traits::length(zero) != 0)
        return 4;
    using text = s::basic_string<char, s::char_traits<char>, asc::arena_allocator<char>>;
    static_assert(s::is_same_v<text::const_iterator, const char*>);
    static_assert(s::is_same_v<text::const_pointer, const char*>);
    static_assert(s::is_same_v<text::const_reference, const char&> && !s::is_assignable_v<text::const_reference, char>);
    const char data[] = {static_cast<char>('a' + seed), '\0'};
    text::const_pointer first = data;
    text::const_iterator end = first + 1;
    text::const_reference c = *first;
    return &c == first && c == static_cast<char>('a' + seed) && *end == '\0' ? 0 : 1;
}
}  // namespace asc_stl_test_string

#endif  // asc_stl_lib_guard_test_cases_asc_std_string_simd_checks_h
