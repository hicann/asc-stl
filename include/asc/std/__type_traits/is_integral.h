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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_integral_h
#define asc_stl_lib_guard_std_detail_type_traits_is_integral_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/remove_cv.h>

// <asc/__config> does not define the asc_stl_lib_detail_has_int128() gate:
// the compiler-provided 128-bit integer types are available on LP64 Linux
// targets unless explicitly disabled.
#if !defined(asc_stl_lib_detail_has_int128)
#if !defined(asc_stl_lib_disable_int128_support) && (defined(__linux__) || defined(__LP64__)) && \
    defined(__SIZEOF_INT128__)
#define asc_stl_lib_detail_has_int128() 1
#else
#define asc_stl_lib_detail_has_int128() 0
#endif
#endif  // asc_stl_lib_detail_has_int128

CANN_ASC_STL_BEGIN_NAMESPACE

#if asc_stl_lib_detail_has_builtin(__is_integral)

template <class T>
struct is_integral : bool_constant<__is_integral(T)> {};

template <class T>
inline constexpr bool is_integral_v = __is_integral(T);

#else

template <class T>
inline constexpr bool __is_integral_helper_v = false;

template <>
inline constexpr bool __is_integral_helper_v<bool> = true;

template <>
inline constexpr bool __is_integral_helper_v<char> = true;

#if asc_stl_lib_detail_has_char8_t()
template <>
inline constexpr bool __is_integral_helper_v<char8_t> = true;
#endif

template <>
inline constexpr bool __is_integral_helper_v<char16_t> = true;

template <>
inline constexpr bool __is_integral_helper_v<char32_t> = true;

template <>
inline constexpr bool __is_integral_helper_v<wchar_t> = true;

template <>
inline constexpr bool __is_integral_helper_v<signed char> = true;

template <>
inline constexpr bool __is_integral_helper_v<short> = true;

template <>
inline constexpr bool __is_integral_helper_v<int> = true;

template <>
inline constexpr bool __is_integral_helper_v<long> = true;

template <>
inline constexpr bool __is_integral_helper_v<long long> = true;

#if asc_stl_lib_detail_has_int128()
template <>
inline constexpr bool __is_integral_helper_v<__int128_t> = true;
#endif  // asc_stl_lib_detail_has_int128()

template <>
inline constexpr bool __is_integral_helper_v<unsigned char> = true;

template <>
inline constexpr bool __is_integral_helper_v<unsigned short> = true;

template <>
inline constexpr bool __is_integral_helper_v<unsigned int> = true;

template <>
inline constexpr bool __is_integral_helper_v<unsigned long> = true;

template <>
inline constexpr bool __is_integral_helper_v<unsigned long long> = true;

#if asc_stl_lib_detail_has_int128()
template <>
inline constexpr bool __is_integral_helper_v<__uint128_t> = true;
#endif  // asc_stl_lib_detail_has_int128()

template <class T>
inline constexpr bool is_integral_v = __is_integral_helper_v<asc::std::remove_cv_t<T> >;

template <class T>
struct is_integral : bool_constant<is_integral_v<T> > {};

#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_integral_h
