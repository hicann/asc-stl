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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_unsigned_integer_h
#define asc_stl_lib_guard_std_detail_type_traits_is_unsigned_integer_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/remove_cv.h>

// <asc/__config> does not define the asc_stl_lib_detail_has_int128() gate:
// the compiler-provided 128-bit integer types are available on LP64 Linux
// targets unless explicitly disabled. Same inline copy as is_signed_integer.h.
#if !defined(asc_stl_lib_detail_has_int128)
#if !defined(asc_stl_lib_disable_int128_support) && (defined(__linux__) || defined(__LP64__)) && \
    defined(__SIZEOF_INT128__)
#define asc_stl_lib_detail_has_int128() 1
#else
#define asc_stl_lib_detail_has_int128() 0
#endif
#endif  // asc_stl_lib_detail_has_int128

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
inline constexpr bool __is_unsigned_integer_v = false;

template <>
inline constexpr bool __is_unsigned_integer_v<unsigned char> = true;

template <>
inline constexpr bool __is_unsigned_integer_v<unsigned short> = true;

template <>
inline constexpr bool __is_unsigned_integer_v<unsigned int> = true;

template <>
inline constexpr bool __is_unsigned_integer_v<unsigned long> = true;

template <>
inline constexpr bool __is_unsigned_integer_v<unsigned long long> = true;

#if asc_stl_lib_detail_has_int128()
template <>
inline constexpr bool __is_unsigned_integer_v<__uint128_t> = true;
#endif  // asc_stl_lib_detail_has_int128()

template <class T>
inline constexpr bool __is_cv_unsigned_integer_v = __is_unsigned_integer_v<asc::std::remove_cv_t<T>>;

template <bool, class Result>
struct __unsigned_integer_result {};

template <class Result>
struct __unsigned_integer_result<true, Result> {
    using type = Result;
};

template <class T, class Result>
using __unsigned_integer_result_t = typename __unsigned_integer_result<__is_cv_unsigned_integer_v<T>, Result>::type;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_unsigned_integer_h
