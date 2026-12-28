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

#include <asc/std/cwchar>
#include <asc/std/new>

#include <asc/std/limits>

namespace asc_stl_test_cwchar {

asc_stl_lib_api asc_stl_lib_detail_no_inline int private_conversions(int seed)
{
    wchar_t local[] = {L'A', static_cast<wchar_t>(L'B' + seed - 7), 0};
    if (asc::std::wcslen(local) != 2 || asc::std::wcschr(local, L'B') != local + 1)
        return 1;
    char text[] = {static_cast<char>('Z' + seed - 7), 0};
    wchar_t wc = 0;
    asc::std::mbstate_t state{};
    if (asc::std::mbrtowc(&wc, text, 1, &state) != 1 || wc != L'Z')
        return 2;
    const char* input = text;
    wchar_t wide[2] = {L'!', L'!'};
    return asc::std::mbsrtowcs(wide, &input, 2, &state) != 1 || input || wide[0] != L'Z' || wide[1] != 0;
}

struct buffers {
    wchar_t word[4] = {L'a', L'b', L'a', 0};
    wchar_t needle[3] = {L'a', L'b', 0};
    wchar_t empty[1] = {0};
    wchar_t buf[9] = {0, 0, 0, 0, 0, 0, 0, 0, L'!'};
    wchar_t tokens[5] = {L'x', L',', L',', L'y', 0};
    wchar_t separators[2] = {L',', 0};
    wchar_t* cursor = nullptr;
    asc::std::mbstate_t state{};
    char text[3] = {'A', 'B', 0};
    char output[4] = {'?', '?', '?', '!'};
    const char* input = nullptr;
    const wchar_t* wide = nullptr;
    wchar_t wc = 0;
};

asc_stl_lib_api int check_empty_queries(buffers& data)
{
    namespace s = ::asc::std;
    const auto& empty = data.empty;
    const auto& word = data.word;
    const auto& different = data.separators;
    if (s::wcslen(empty) != 0 || s::wcschr(empty, 0) != empty || s::wcsrchr(word, 0) != word + 3 ||
        s::wcscmp(word, word) != 0 || s::wcscmp(empty, word) >= 0 || s::wcscoll(empty, word) >= 0 ||
        s::wcsncmp(word, different, 0) != 0 || s::wcsspn(word, empty) != 0 || s::wcscspn(word, empty) != 3 ||
        s::wcsstr(word, different) != nullptr || s::wcspbrk(word, different) != nullptr)
        return 1;
    return 0;
}

asc_stl_lib_api int check_zero_length_writes(buffers& data)
{
    namespace s = ::asc::std;
    auto& dst = data.buf;
    const auto& empty = data.empty;
    const auto& word = data.word;
    dst[0] = L'z';
    dst[1] = 0;
    dst[2] = L'!';
    if (s::wcscat(dst, empty) != dst || s::wcsncat(dst, word, 0) != dst || s::wcsncpy(dst, word, 0) != dst ||
        dst[0] != L'z' || dst[1] != 0 || dst[2] != L'!')
        return 2;
    constexpr auto empty_count = 0;
    if (s::wmemset(dst, L'x', empty_count) != dst || s::wmemcpy(dst, word, 0) != dst ||
        s::wmemchr(dst, L'z', 0) != nullptr || s::wmemcmp(dst, word, 0) != 0 || dst[0] != L'z' ||
        s::wcscpy(dst, empty) != dst || dst[0] != 0)
        return 3;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int empty_ranges(buffers& data)
{
    namespace s = asc::std;
    if (const int failure = check_empty_queries(data))
        return failure;
    if (const int failure = check_zero_length_writes(data))
        return failure;
    auto& dst = data.buf;
    const auto& word = data.word;
    s::wmemcpy(dst, word, 4);
    if (s::wmemmove(dst, dst + 1, 3) != dst || dst[0] != L'b' || dst[1] != L'a' || dst[2] != 0)
        return 4;
    if (s::wmemcmp(dst, word, 1) <= 0 || s::wmemcmp(word, dst, 1) >= 0)
        return 5;
    return 0;
}

#if asc_stl_lib_detail_device_compilation()
asc_stl_lib_api asc_stl_lib_detail_no_inline int conversion_edges(buffers& data)
{
    namespace s = asc::std;
    static_assert(WEOF == static_cast<s::wint_t>(-1));
    if (s::btowc(0x7f) != static_cast<s::wint_t>(0x7f) || s::btowc(0x80) != WEOF || s::btowc(-1) != WEOF ||
        s::wctob(static_cast<s::wint_t>(0x7f)) != 0x7f || s::wctob(WEOF) != -1 || s::wctob(0x80) != -1)
        return 1;
    data.state.state = 7;
    if (s::mbsinit(&data.state) || !s::mbsinit(nullptr))
        return 2;
    data.state = {};
    data.text[0] = static_cast<char>(0x80);
    data.wc = L'X';
    const auto error = static_cast<__SIZE_TYPE__>(-1);
    if (s::mbrtowc(&data.wc, data.text, 1, &data.state) != error || data.wc != L'X' ||
        s::mbrlen(data.text, 1, nullptr) != error)
        return 3;
    data.text[0] = 'A';
    return 0;
}
#endif

asc_stl_lib_api int check_wide_search(buffers* storage, int seed)
{
    auto& word = storage->word;
    const wchar_t* read = word;
    const auto& needle = storage->needle;
    const auto& empty = storage->empty;
    word[2] = static_cast<wchar_t>(L'a' + seed - 7);
    if (asc::std::wcslen(word) != 3 || asc::std::wcscmp(word, needle) <= 0 || asc::std::wcsncmp(word, needle, 2) ||
        asc::std::wcscoll(word, needle) <= 0 || asc::std::wcschr(word, 0) != word + 3 ||
        asc::std::wcschr(read, L'b') != read + 1 || asc::std::wcsrchr(word, L'a') != word + 2 ||
        asc::std::wcsrchr(read, L'z') != nullptr || asc::std::wcsstr(word, empty) != word ||
        asc::std::wcsstr(read, needle) != read || asc::std::wcspbrk(word, empty) != nullptr ||
        asc::std::wcspbrk(read, needle + 1) != read + 1 || asc::std::wcsspn(word, needle) != 3 ||
        asc::std::wcscspn(word, needle + 1) != 1)
        return 1;
    return 0;
}

asc_stl_lib_api int check_wide_mutation(buffers* storage)
{
    auto& word = storage->word;
    const wchar_t* read = word;
    const auto& needle = storage->needle;
    auto& buf = storage->buf;
    if (asc::std::wcscpy(buf, word) != buf || asc::std::wcscat(buf, needle) != buf ||
        asc::std::wcsncat(buf, needle, 1) != buf || buf[5] != L'a' || buf[6] != 0 ||
        asc::std::wcsncpy(buf, needle, 5) != buf || buf[4] != 0 || buf[8] != L'!')
        return 2;
    if (asc::std::wmemset(buf, L'!', 6) != buf || asc::std::wmemcpy(buf, word, 4) != buf ||
        asc::std::wmemmove(buf + 1, buf, 4) != buf + 1 || asc::std::wmemcmp(buf + 1, word, 4) ||
        asc::std::wmemchr(buf, L'b', 5) != buf + 2 || asc::std::wmemchr(read, L'b', 1) || buf[5] != L'!')
        return 3;
    return 0;
}

asc_stl_lib_api int check_wide_conversion(buffers* storage)
{
    auto& buf = storage->buf;
    auto& state = storage->state;
    auto& text = storage->text;
    auto& output = storage->output;
    auto& input = storage->input;
    auto& wc = storage->wc;
    input = text;
    if (!asc::std::mbsinit(&state) || asc::std::mbrlen(text, 1, &state) != 1 ||
        asc::std::mbrtowc(&wc, text, 1, &state) != 1 || wc != L'A' || asc::std::wcrtomb(output, wc, &state) != 1 ||
        output[0] != 'A' || asc::std::mbsrtowcs(buf, &input, 3, &state) != 2 || input || buf[1] != L'B')
        return 6;
    auto& wide = storage->wide;
    wide = buf;
    if (asc::std::wcsrtombs(output, &wide, 3, &state) != 2 || wide || output[1] != 'B' || output[2] || output[3] != '!')
        return 7;
    return 0;
}

asc_stl_lib_api int check_wide_errors(buffers* storage)
{
    auto& word = storage->word;
    const auto& needle = storage->needle;
    auto& buf = storage->buf;
    auto& state = storage->state;
    auto& text = storage->text;
    auto& output = storage->output;
    auto& input = storage->input;
    auto& wide = storage->wide;
    const auto error = static_cast<__SIZE_TYPE__>(-1);
    const auto incomplete = static_cast<__SIZE_TYPE__>(-2);
    if (asc::std::mbrlen(text, 0, &state) != incomplete || asc::std::mbrtowc(nullptr, nullptr, 0, &state) != 0 ||
        asc::std::wcrtomb(nullptr, L'X', &state) != 1 || asc::std::wcsxfrm(nullptr, needle, 0) != 2)
        return 8;
    input = text;
    wide = word;
    if (asc::std::mbsrtowcs(nullptr, &input, 0, &state) != 2 || input != text ||
        asc::std::wcsrtombs(nullptr, &wide, 0, &state) != 3 || wide != word ||
        asc::std::mbsrtowcs(buf, &input, 1, &state) != 1 || input != text + 1 || buf[0] != L'A' ||
        asc::std::wcsrtombs(output, &wide, 1, &state) != 1 || wide != word + 1 || output[0] != 'a')
        return 9;
    text[1] = static_cast<char>(0xff);
    word[1] = static_cast<wchar_t>(0x100);
    if (asc::std::mbsrtowcs(buf, &input, 2, &state) != error || input != text + 1)
        return 10;
    state = {};
    if (asc::std::wcsrtombs(output, &wide, 2, &state) != error || wide != word + 1)
        return 11;
    state = {};
    if (asc::std::wcrtomb(output, word[1], &state) != error)
        return 12;
    return 0;
}

asc_stl_lib_api int check_wide_tokens(buffers* storage)
{
    const auto& needle = storage->needle;
    auto& buf = storage->buf;
    auto& cursor = storage->cursor;
    auto& tokens = storage->tokens;
    const auto& separators = storage->separators;
    if (asc::std::wcstok(tokens, separators, &cursor) != tokens ||
        asc::std::wcstok(nullptr, separators, &cursor) != tokens + 3 || asc::std::wcstok(nullptr, separators, &cursor))
        return 4;
    if (asc::std::wcsxfrm(buf, needle, 5) != 2 || asc::std::wcscmp(buf, needle) || asc::std::btowc('A') != L'A' ||
        asc::std::wctob(L'B') != 'B')
        return 5;
    return 0;
}

asc_stl_lib_api int check(int seed, void* workspace)
{
    constexpr const wchar_t* absent = NULL;
    static_assert(absent == nullptr);
    static_assert(WCHAR_MIN == asc::std::numeric_limits<wchar_t>::min());
    static_assert(WCHAR_MAX == asc::std::numeric_limits<wchar_t>::max() && WCHAR_MAX > WCHAR_MIN);
    auto* storage = static_cast<buffers*>(workspace);
    ::new (workspace) buffers{};
    if (const int failure = empty_ranges(*storage))
        return 20 + failure;
#if asc_stl_lib_detail_device_compilation()
    if (const int failure = conversion_edges(*storage))
        return 30 + failure;
#endif
    if (const int failure = check_wide_search(storage, seed))
        return failure;
    if (const int failure = check_wide_mutation(storage))
        return failure;
    if (const int failure = check_wide_tokens(storage))
        return failure;
    if (const int failure = check_wide_conversion(storage))
        return failure;

    if (const int failure = check_wide_errors(storage))
        return failure;
    return private_conversions(seed) ? 13 : 0;
}

}  // namespace asc_stl_test_cwchar
