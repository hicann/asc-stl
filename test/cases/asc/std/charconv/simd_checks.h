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

#ifndef asc_stl_lib_guard_test_cases_asc_std_charconv_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_charconv_simd_checks_h

#include <asc/std/charconv>

namespace asc_stl_test_charconv {
asc_stl_lib_api int check_charconv_round_trip(int seed)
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

asc_stl_lib_api int check(int seed)
{
    namespace s = ::asc::std;
    using fmt = s::chars_format;
    const auto common = fmt::fixed | fmt::scientific;
    if (common != fmt::general || (common ^ fmt::fixed) != fmt::scientific ||
        static_cast<unsigned>(common & fmt::hex) != 0)
        return 4;
    char guard[] = {'L', 'R'};
    const auto ok = s::to_chars(guard, guard + 1, 0);
    const auto full = s::to_chars(guard + 1, guard + 1, seed);
    if (!static_cast<bool>(ok) || static_cast<bool>(full) || full.ptr != guard + 1 || guard[1] != 'R')
        return 5;
    const s::to_chars_result same{ok.ptr, ok.ec}, different_end{guard, ok.ec};
    if (!(ok == same) || ok != same || ok == different_end || !(ok != full))
        return 6;
    int unchanged = seed;
    const auto rejected = s::from_chars(guard + 1, guard + 2, unchanged);
    if (static_cast<bool>(rejected) || rejected.ptr != guard + 1 || unchanged != seed ||
        !static_cast<bool>(s::from_chars(guard, guard + 1, unchanged)) || unchanged != 0)
        return 7;
    return check_charconv_round_trip(seed);
}
}  // namespace asc_stl_test_charconv

#endif  // asc_stl_lib_guard_test_cases_asc_std_charconv_simd_checks_h
