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

#pragma once

#include <asc/std/cctype>

namespace asc_stl_test_cctype {

asc_stl_lib_api int check_byte_classes(int i, bool upper, bool lower, bool digit)
{
    if ((asc::std::isalpha(i) != 0) != (upper || lower))
        return 1;
    if ((asc::std::isalnum(i) != 0) != (upper || lower || digit))
        return 2;
    if ((asc::std::isblank(i) != 0) != (i == ' ' || i == '\t'))
        return 3;
    if ((asc::std::iscntrl(i) != 0) != (i < 32 || i == 127))
        return 4;
    if ((asc::std::isdigit(i) != 0) != (digit))
        return 5;
    if ((asc::std::isgraph(i) != 0) != (i >= 33 && i <= 126))
        return 6;
    if ((asc::std::islower(i) != 0) != (lower))
        return 7;
    return 0;
}

asc_stl_lib_api int check_byte_printability(int i, bool upper, bool lower, bool digit)
{
    if ((asc::std::isprint(i) != 0) != (i >= 32 && i <= 126))
        return 8;
    if ((asc::std::ispunct(i) != 0) != (i >= 33 && i <= 126 && !digit && !upper && !lower))
        return 9;
    if ((asc::std::isspace(i) != 0) != (i == ' ' || (i >= 9 && i <= 13)))
        return 10;
    if ((asc::std::isupper(i) != 0) != (upper))
        return 11;
    if ((asc::std::isxdigit(i) != 0) != (digit || (i >= 'a' && i <= 'f') || (i >= 'A' && i <= 'F')))
        return 12;
    return 0;
}

asc_stl_lib_api int check_byte_eof()
{
    if (asc::std::isalnum(-1) || asc::std::isalpha(-1) || asc::std::isblank(-1) || asc::std::iscntrl(-1) ||
        asc::std::isdigit(-1) || asc::std::isgraph(-1) || asc::std::islower(-1) || asc::std::isprint(-1) ||
        asc::std::ispunct(-1) || asc::std::isspace(-1) || asc::std::isupper(-1) || asc::std::isxdigit(-1))
        return 15;
    if (asc::std::tolower(-1) != -1 || asc::std::toupper(-1) != -1)
        return 16;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    for (unsigned offset = 0; offset < 256; ++offset) {
        const int i = static_cast<int>((offset + static_cast<unsigned>(seed)) & 255u);
        const bool upper = i >= 'A' && i <= 'Z';
        const bool lower = i >= 'a' && i <= 'z';
        const bool digit = i >= '0' && i <= '9';
        if (const int failure = check_byte_classes(i, upper, lower, digit))
            return failure;
        if (const int failure = check_byte_printability(i, upper, lower, digit))
            return failure;
        if (asc::std::tolower(i) != static_cast<decltype(asc::std::tolower(i))>(upper ? i + 32 : i) ||
            asc::std::toupper(i) != static_cast<decltype(asc::std::toupper(i))>(lower ? i - 32 : i))
            return 13;
    }
    // The end-of-file sentinel is outside all character classes.
    if (const int failure = check_byte_eof())
        return failure;
    return 0;
}

}  // namespace asc_stl_test_cctype
