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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstring_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cstring_device_checks_h

#include <asc/std/cstring>

namespace asc_stl_test_cstring {
template <class InputType, class OutputType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_memory_writes(InputType& input, OutputType& output)
{
    namespace s = ::asc::std;
    if (s::memcpy(output + 1, input, 4) != output + 1 || s::memcmp(output + 1, input, 4) != 0 ||
        s::memmove(output + 2, output + 1, 3) != output + 2 || output[2] != input[0] || output[3] != 'i' ||
        output[4] != 'j' || output[0] != 'L' || output[5] != 'R')
        return 3;
    return s::memset(output + 1, '0', 2) == output + 1 && output[1] == '0' && output[2] == '0' && output[3] == 'i' ? 0 :
                                                                                                                     4;
}

// Keep the local string buffers in separate SIMT frames to bound stack usage.
asc_stl_lib_api asc_stl_lib_detail_no_inline int bounded_copy(int seed)
{
    namespace s = ::asc::std;
    const void* absent = NULL;
    static_assert(sizeof(s::size_t) == sizeof(sizeof(char)) && s::size_t(-1) > 0);
    if (absent != nullptr)
        return 13;
    const char input[] = {static_cast<char>('a' + seed), 'i', 'j', '\0'};
    char output[] = {'L', 'k', '\0', '?', '?', 'R'};
    if (s::strncat(output + 1, input, 2) != output + 1 || output[1] != 'k' || output[2] != input[0] ||
        output[3] != 'i' || output[4] != '\0' || output[0] != 'L' || output[5] != 'R')
        return 1;
    const char fixed_width_input[] = {input[0], input[1]};
    if (s::strncpy(output + 1, fixed_width_input, sizeof(fixed_width_input)) != output + 1 || output[1] != input[0] ||
        output[2] != 'i' || output[3] != 'i' || output[5] != 'R')
        return 2;
    return check_memory_writes(input, output);
}

asc_stl_lib_api int check_unsigned_order(int seed)
{
    namespace s = ::asc::std;
    const char high[] = {static_cast<char>(0x80U + (static_cast<unsigned>(seed) & 7U)), 0};
    const char low[] = {0x7f, 0};
    if (s::strcmp(high, low) <= 0 || s::strcmp(low, high) >= 0 || s::strncmp(high, low, 0) != 0 ||
        s::strncmp(high, low, 1) <= 0)
        return 4;
    return 0;
}

template <class TextType, class OtherType, class EmptyType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_zero_length(
    TextType& text, OtherType& other, EmptyType& empty)
{
    namespace s = ::asc::std;
    if (s::memchr(text, 'a', 0) != nullptr || s::memcmp(text, other, 0) != 0 || s::memcpy(text, other, 0) != text ||
        s::memmove(text, text, sizeof(text)) != text || s::memset(text, 'X', 0) != text || text[0] != 'a' ||
        text[3] != '!')
        return 1;
    // Keep the zero-length copy as a runtime check so GCC accepts this deliberate no-op.
    const volatile s::size_t copy_count = 0;
    // NOLINTNEXTLINE(runtime/printf)
    if (s::strcat(text, empty) != text || s::strncat(text, other, 0) != text ||
        s::strncpy(text, other, copy_count) != text || text[0] != 'a' || text[1] != 'b' || text[2] != 0 ||
        text[3] != '!')
        return 2;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int empty_and_ordered(int seed)
{
    namespace s = ::asc::std;
    char empty[] = {0};
    char text[] = {'a', 'b', 0, '!'};
    const char other[] = {'z', 0};
    if (const int failure = check_zero_length(text, other, empty))
        return failure;
    const char absent[] = {'a', 'c', 0};
    if (s::strstr(text, absent) != nullptr || s::strpbrk(text, other) != nullptr || s::strspn(text, empty) != 0 ||
        s::strcspn(text, empty) != 2 || s::strchr(empty, 0) != empty || s::strrchr(text, 0) != text + 2)
        return 3;
    if (const int failure = check_unsigned_order(seed))
        return failure;
    // NOLINTNEXTLINE(runtime/printf)
    if (s::strcpy(text, empty) != text || s::strlen(text) != 0 || text[1] != 'b' || text[3] != '!')
        return 5;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_string_search(char (&buf)[16])
{
    const char initial[] = {'a', 'b', 'c', 'a', 0};
    const char near[] = {'a', 'b', 'c', 'z', 0};
    const char prefix[] = {'a', 'b', 'c', 0};
    const char xc[] = {'x', 'c', 0};
    const char ab[] = {'a', 'b', 0};
    const char bc[] = {'b', 'c', 0};
    const char empty[] = {0};
    const char* const text = buf;
    char* copied = asc::std::strcpy(buf, initial);  // NOLINT(runtime/printf)
    if (copied != buf || asc::std::strlen(buf) != 4 || asc::std::strchr(buf, 'a') != buf ||
        asc::std::strchr(text, 0) != text + 4 || asc::std::strrchr(buf, 'a') != buf + 3 ||
        asc::std::strrchr(text, 'x') != nullptr || asc::std::strncmp(buf, near, 3) != 0 ||
        asc::std::strcmp(buf, prefix) <= 0)
        return 1;
    if (asc::std::strpbrk(buf, xc) != buf + 2 || asc::std::strpbrk(text, empty) != nullptr ||
        asc::std::strstr(buf, bc) != buf + 1 || asc::std::strstr(text, empty) != text ||
        asc::std::strspn(buf, ab) != 2 || asc::std::strcspn(text, bc) != 1)
        return 2;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_string_writes(char (&buf)[16])
{
    const char xy[] = {'x', 'y', 'z', 0};
    const char w[] = {'w', 0};
    const char q[] = {'q', 0};
    const char appended[] = {'a', 'b', 'c', 'a', 'x', 'y', 0};
    if (asc::std::strcat(buf, w) != buf || buf[4] != 'w' || buf[5] != 0)  // NOLINT(runtime/printf)
        return 8;
    buf[4] = 0;
    if (asc::std::strncat(buf, xy, 2) != buf || asc::std::strcmp(buf, appended) != 0)
        return 3;
    if (asc::std::strncpy(buf, q, 4) != buf || buf[0] != 'q' || buf[1] || buf[2] || buf[3] || buf[4] != 'x')
        return 4;
    return 0;
}

asc_stl_lib_api int check_byte_operations(int seed)
{
    unsigned char bytes[] = {0, 4, static_cast<unsigned char>(seed + 121), 255, 128};
    const unsigned char* src = bytes;
    unsigned char copy[6] = {0, 0, 0, 0, 0, 99};
    if (asc::std::memcpy(copy, src, 5) != copy || asc::std::memcmp(copy, src, 5) != 0 || copy[5] != 99 ||
        asc::std::memchr(copy, 128, 5) != copy + 2 || asc::std::memchr(src, 255, 3) != nullptr)
        return 5;
    copy[3] = 0;
    if (asc::std::memcmp(copy, src, 5) >= 0)
        return 9;
    copy[3] = 255;
    if (asc::std::memmove(copy + 1, copy, 4) != copy + 1 || copy[3] != 128 || copy[4] != 255 ||
        asc::std::memmove(copy, copy + 1, 4) != copy || asc::std::memcmp(copy, bytes, 4) != 0)
        return 6;
    if (asc::std::memset(copy, -1, 2) != copy || copy[0] != 255 || copy[1] != 255 || copy[2] != 128)
        return 7;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    // Use local arrays, since device string literals can reside in GM.
    char buf[16] = {};
    if (const int failure = check_string_search(buf))
        return failure;
    if (const int failure = check_string_writes(buf))
        return failure;
    if (const int failure = check_byte_operations(seed))
        return failure;
    if (const int failure = empty_and_ordered(seed))
        return 20 + failure;
    if (const int failure = bounded_copy(seed))
        return 10 + failure;
    return 0;
}
}  // namespace asc_stl_test_cstring

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstring_device_checks_h
