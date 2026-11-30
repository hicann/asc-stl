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

#ifndef ASC_STL_TEST_CHARCONV_SIMD_CHECKS_H
#define ASC_STL_TEST_CHARCONV_SIMD_CHECKS_H

#include <asc/std/charconv>

namespace asc_stl_test_charconv {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = ::asc::std;
    char buffer[] = {'L', '?', '?', '?', '?', 'R'};
    const auto written = s::to_chars(buffer + 1, buffer + 5, -seed, 2);
    if (written.ec != s::errc{} || written.ptr != buffer + 5 || buffer[0] != 'L' || buffer[5] != 'R' ||
        buffer[1] != '-' || buffer[2] != '1' || buffer[3] != '1' || buffer[4] != '1')
        return 1;
    int recovered = 0;
    const auto parsed = s::from_chars(buffer + 1, buffer + 6, recovered, 2);
    if (parsed.ec != s::errc{} || parsed.ptr != written.ptr || recovered != -seed)
        return 2;
    const auto overflow = s::to_chars(buffer + 1, buffer + 2, -seed, 2);
    return overflow.ec == s::errc::value_too_large && overflow.ptr == buffer + 2 && buffer[0] == 'L' &&
            buffer[5] == 'R' ?
        0 :
        3;
}
}  // namespace asc_stl_test_charconv

#endif  // ASC_STL_TEST_CHARCONV_SIMD_CHECKS_H
