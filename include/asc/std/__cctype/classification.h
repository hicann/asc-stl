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

#ifndef asc_stl_lib_guard_std_detail_cctype_classification_h
#define asc_stl_lib_guard_std_detail_cctype_classification_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

// Implementation root for the later public <asc/std/cctype>: Host delegates
// to the system locale while Device implements the fixed C locale with pure
// integer range semantics. The fixed-C-locale predicates live as constexpr
// detail cores so in-library constant evaluation (charconv/format parsing
// and similar) can reuse them on the host side as well, while the public
// facades keep their registered non-constexpr signatures.
//
// Out-of-domain inputs: Device classifies EOF and every other value outside
// [0, 127] as false per the fixed C locale. Host preserves the C standard
// contract instead, where a value that is neither representable as unsigned
// char nor EOF is undefined behavior -- do not extrapolate the lenient
// device behavior to host builds.

#if !asc_stl_lib_detail_device_compilation()
#include <cctype>
#endif

asc_stl_lib_begin_namespace

namespace detail {

asc_stl_lib_api constexpr bool is_upper(int value) noexcept
{
    return value >= 'A' && value <= 'Z';
}

asc_stl_lib_api constexpr bool is_lower(int value) noexcept
{
    return value >= 'a' && value <= 'z';
}

asc_stl_lib_api constexpr bool is_alpha(int value) noexcept
{
    return is_upper(value) || is_lower(value);
}

asc_stl_lib_api constexpr bool is_digit(int value) noexcept
{
    return value >= '0' && value <= '9';
}

asc_stl_lib_api constexpr bool is_xdigit(int value) noexcept
{
    return is_digit(value) || (value >= 'A' && value <= 'F') || (value >= 'a' && value <= 'f');
}

asc_stl_lib_api constexpr bool is_alnum(int value) noexcept
{
    return is_alpha(value) || is_digit(value);
}

asc_stl_lib_api constexpr bool is_blank(int value) noexcept
{
    return value == ' ' || value == '\t';
}

asc_stl_lib_api constexpr bool is_space(int value) noexcept
{
    return value == ' ' || (value >= '\t' && value <= '\r');
}

asc_stl_lib_api constexpr bool is_cntrl(int value) noexcept
{
    return (value >= 0 && value < 0x20) || value == 0x7f;
}

asc_stl_lib_api constexpr bool is_print(int value) noexcept
{
    return value >= 0x20 && value <= 0x7e;
}

asc_stl_lib_api constexpr bool is_graph(int value) noexcept
{
    return value >= 0x21 && value <= 0x7e;
}

asc_stl_lib_api constexpr bool is_punct(int value) noexcept
{
    return is_graph(value) && !is_alnum(value);
}

asc_stl_lib_api constexpr int to_lower(int value) noexcept
{
    return is_upper(value) ? value + ('a' - 'A') : value;
}

asc_stl_lib_api constexpr int to_upper(int value) noexcept
{
    return is_lower(value) ? value - ('a' - 'A') : value;
}

}  // namespace detail

asc_stl_lib_api int isupper(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_upper(value);
#else
    return ::std::isupper(value);
#endif
}

asc_stl_lib_api int islower(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_lower(value);
#else
    return ::std::islower(value);
#endif
}

asc_stl_lib_api int isalpha(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_alpha(value);
#else
    return ::std::isalpha(value);
#endif
}

asc_stl_lib_api int isdigit(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_digit(value);
#else
    return ::std::isdigit(value);
#endif
}

asc_stl_lib_api int isxdigit(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_xdigit(value);
#else
    return ::std::isxdigit(value);
#endif
}

asc_stl_lib_api int isalnum(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_alnum(value);
#else
    return ::std::isalnum(value);
#endif
}

asc_stl_lib_api int isblank(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_blank(value);
#else
    return ::std::isblank(value);
#endif
}

asc_stl_lib_api int isspace(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_space(value);
#else
    return ::std::isspace(value);
#endif
}

asc_stl_lib_api int iscntrl(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_cntrl(value);
#else
    return ::std::iscntrl(value);
#endif
}

asc_stl_lib_api int isprint(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_print(value);
#else
    return ::std::isprint(value);
#endif
}

asc_stl_lib_api int isgraph(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_graph(value);
#else
    return ::std::isgraph(value);
#endif
}

asc_stl_lib_api int ispunct(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::is_punct(value);
#else
    return ::std::ispunct(value);
#endif
}

asc_stl_lib_api int tolower(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::to_lower(value);
#else
    return ::std::tolower(value);
#endif
}

asc_stl_lib_api int toupper(int value) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return ::asc::std::detail::to_upper(value);
#else
    return ::std::toupper(value);
#endif
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_cctype_classification_h
