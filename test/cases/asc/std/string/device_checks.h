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

#ifndef asc_stl_lib_guard_test_cases_asc_std_string_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_string_device_checks_h

#include <asc/std/string>
#include <asc/std/utility>
#include "../../../../support/inline_arena_allocator.h"

#include "character_traits_checks.h"

namespace asc_stl_test_string {
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline void prepare_strings(char* suffix, int seed)
{
    suffix[0] = static_cast<char>('x' + seed - 7);
    suffix[1] = 'y';
    suffix[2] = '\0';
    char* expected = suffix + 3;
    expected[0] = 'a';
    expected[1] = 'd';
    expected[2] = 'c';
    expected[3] = '!';
    for (int i = 4; i < 10; ++i)
        expected[i] = static_cast<char>('x' + (i - 4) % 3);
    expected[10] = '\0';
}

template <class SType, class CType, class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_initial_string(
    SType& s, const CType& c, StateType& state)
{
    if (s.get_allocator().state != &state || c.front() != 'a' || c.back() != 'c' || s.front() != 'a' ||
        s.back() != 'c' || s.begin() != s.data() || s.end() != s.data() + 3 || c.begin() != c.data() ||
        c.end() != c.data() + 3 || c[1] != 'b' || c.c_str()[3] != 0)
        return 1;
    return 0;
}

template <class SType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_self_append(
    SType& s, int seed, char* suffix, char* expected)
{
    using traits = asc::std::char_traits<char>;
    s.reserve(static_cast<unsigned>(seed + 33));
    s[1] = 'd';
    s += '!';
    s += suffix;
    s.push_back('z');
    s.append(s.data() + 4);
    if (s.length() != 10 || s.capacity() < 40 || traits::compare(s.c_str(), expected, 11))
        return 2;
    s = s.c_str() + 4;
    if (s.size() != 6 || traits::compare(s.data(), expected + 4, 7))
        return 3;
    return 0;
}

template <class SType, class CType, class StateType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_reserved_capacity(
    SType& s, const CType& c, StateType& state)
{
    const auto capacity = s.capacity();
    char* address = s.data();
    const auto allocations = state.allocations;
    s.reserve(capacity);
    s.reserve(0);
    if (s.data() != address || s.capacity() != capacity || state.allocations != allocations)
        return 6;
    s.clear();
    if (c.begin() != c.end() || c.length() || c.get_allocator().state != &state || c.c_str()[0] != 0)
        return 7;
    return 0;
}

template <class SType, class CType>
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_string_terminator(
    SType& s, const CType& c, char* suffix)
{
    if (&s.append(suffix + 2) != &s || &((s += suffix + 2) += char{}) != &s || s.size() != 1 || c.front() != 0 ||
        c.back() != 0 || c.c_str()[1] != 0)
        return 8;
    s.push_back('q');
    if (s.end() - s.begin() != 2 || c[0] != 0 || c[1] != 'q' || c.c_str()[2] != 0)
        return 9;
    s.clear();
    if (s[0] != char{} || c[0] != char{})
        return 10;
    s.push_back('z');
    if (s[s.size()] != char{} || c[c.size()] != char{} || c[0] != 'z')
        return 11;
    return 0;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    if (int result = check_character_traits(seed))
        return 20 + result;
    using traits = asc::std::char_traits<char>;
    using alloc = asc_stl_test::inline_arena_allocator<char>;
    using text = asc::std::basic_string<char, traits, alloc>;
    static_assert(asc::std::is_same_v<typename text::allocator_type, alloc>);
    namespace s = asc::std;
    static_assert(s::is_same_v<text::iterator, char*> && !s::is_same_v<text::iterator, text::const_iterator>);
    static_assert(
        s::is_same_v<text::pointer, char*> && s::is_same_v<decltype(s::declval<text&>().data()), text::pointer>);
    static_assert(
        s::is_same_v<text::reference, char&> && s::is_same_v<decltype(s::declval<text&>()[0]), text::reference>);
    static_assert(s::is_same_v<text::size_type, __SIZE_TYPE__> && text::size_type(-1) > 0);
    static_assert(s::is_same_v<text::traits_type, traits> && s::is_same_v<text::traits_type::char_type, char>);
    static_assert(s::is_same_v<text::value_type, char> && !s::is_same_v<text::value_type, unsigned char>);
    // Runtime character ranges reside in the same address space as the allocator's buffer.
    auto& state = asc_stl_test::start_inline_arena(workspace);
    char* suffix = static_cast<char*>(workspace) + sizeof(state);
    prepare_strings(suffix, seed);
    char* expected = suffix + 3;
    {
        text s("abc", alloc(&state));
        const text& c = s;
        if (const int failure = check_initial_string(s, c, state))
            return failure;
        if (const int failure = check_self_append(s, seed, suffix, expected))
            return failure;
        if (const int failure = check_reserved_capacity(s, c, state))
            return failure;
        if (const int failure = check_string_terminator(s, c, suffix))
            return failure;
        s.clear();
        text empty{alloc(&state)};
        if (!s.empty() || !empty.empty() || s.c_str()[0] != 0 || empty.data()[0] != 0)
            return 4;
    }
    return state.allocations == state.deallocations ? 0 : 5;
}
}  // namespace asc_stl_test_string

#endif  // asc_stl_lib_guard_test_cases_asc_std_string_device_checks_h
