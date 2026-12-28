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

#include <asc/std/cuchar>

namespace asc_stl_test_cuchar {

#if asc_stl_lib_detail_device_compilation()
template <class StateType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int encode_ascii_edges(StateType& state)
{
    namespace s = asc::std;
    const auto error = static_cast<s::size_t>(-1);
    char bytes[] = {'?', '!'};
    if (s::c16rtomb(bytes, 0x7f, &state) != 1 || bytes[0] != 0x7f || s::c16rtomb(bytes, 0x80, &state) != error ||
        bytes[0] != 0x7f || bytes[1] != '!')
        return 4;
    if (s::c32rtomb(bytes, 0, nullptr) != 1 || bytes[0] != 0 || s::c32rtomb(bytes, 0x80, nullptr) != error ||
        bytes[0] != 0 || bytes[1] != '!')
        return 5;
#if asc_stl_lib_detail_has_char8_t()
    if (s::c8rtomb(bytes, static_cast<char8_t>(0x7f), nullptr) != 1 || bytes[0] != 0x7f ||
        s::c8rtomb(bytes, static_cast<char8_t>(0x80), nullptr) != error || bytes[0] != 0x7f)
        return 6;
#endif
    return 0;
}

template <class StateType, class HighType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int decode_utf8_edges(StateType& state, HighType& high)
{
    namespace s = asc::std;
    const auto error = static_cast<s::size_t>(-1);
    const auto incomplete = static_cast<s::size_t>(-2);
#if asc_stl_lib_detail_has_char8_t()
    char8_t u8 = u8'Q';
    if (s::mbrtoc8(&u8, high, 0, &state) != incomplete || u8 != u8'Q' || s::mbrtoc8(&u8, high, 1, &state) != error ||
        u8 != u8'Q')
        return 9;
    const char edge[] = {0x7f, 0};
    if (s::mbrtoc8(&u8, edge, 1, nullptr) != 1 || u8 != static_cast<char8_t>(0x7f) ||
        s::mbrtoc8(&u8, edge + 1, 1, nullptr) != 0 || u8 != 0)
        return 10;
#endif
    return 0;
}

asc_stl_lib_api int ascii_edges()
{
    namespace s = asc::std;
    const auto error = static_cast<s::size_t>(-1);
    const auto incomplete = static_cast<s::size_t>(-2);
    s::mbstate_t state{};
    if (const int failure = encode_ascii_edges(state))
        return failure;
    const char high[] = {static_cast<char>(0x80)};
    char16_t u16 = u'X';
    char32_t u32 = U'Y';
    if (s::mbrtoc16(&u16, high, 1, nullptr) != error || u16 != u'X' ||
        s::mbrtoc32(&u32, high, 0, nullptr) != incomplete || u32 != U'Y' ||
        s::mbrtoc32(&u32, high, 1, nullptr) != error || u32 != U'Y')
        return 7;
    state.state = 7;
    if (s::mbrtoc32(&u32, high, 0, &state) != incomplete || state.state != 7 ||
        s::mbrtoc32(&u32, nullptr, 1, &state) != 0 || state.state != 0 || u32 != 0)
        return 8;
    if (const int failure = decode_utf8_edges(state, high))
        return failure;
    const char nul[] = {0};
    return s::mbrtoc16(&u16, nul, 1, nullptr) != 0 || u16 != 0 || s::mbrtoc32(nullptr, nul, 1, nullptr) != 0;
}
#endif

asc_stl_lib_api int check()
{
    asc::std::mbstate_t state{};
    char bytes[] = {'?', '!'};
    char16_t u16 = u'X';
    char32_t u32 = U'X';
    if (asc::std::c16rtomb(bytes, u'A', &state) != 1 || bytes[0] != 'A' ||
        asc::std::mbrtoc16(&u16, bytes, 1, &state) != 1 || u16 != u'A' ||
        asc::std::c32rtomb(bytes, U'B', &state) != 1 || bytes[0] != 'B' ||
        asc::std::mbrtoc32(&u32, bytes, 1, &state) != 1 || u32 != U'B' || bytes[1] != '!')
        return 1;
    if (asc::std::mbrtoc16(&u16, bytes, 0, &state) != static_cast<asc::std::size_t>(-2) || u16 != u'A')
        return 2;
#if asc_stl_lib_detail_has_char8_t()
    char8_t u8 = u8'X';
    if (asc::std::c8rtomb(bytes, u8'C', &state) != 1 || bytes[0] != 'C' ||
        asc::std::mbrtoc8(&u8, bytes, 1, &state) != 1 || u8 != u8'C')
        return 3;
#endif
#if asc_stl_lib_detail_device_compilation()
    if (const int status = ascii_edges())
        return status;
#endif
    bytes[0] = 0;
    return asc::std::mbrtoc32(&u32, bytes, 1, &state) != 0 || u32 != 0;
}

}  // namespace asc_stl_test_cuchar
