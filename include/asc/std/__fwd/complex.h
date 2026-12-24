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
#ifndef asc_stl_lib_guard_std_detail_fwd_complex_h
#define asc_stl_lib_guard_std_detail_fwd_complex_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

// Hosted ::std interoperation gate: a host standard library has been pulled in.
#ifndef asc_stl_lib_detail_has_host_std_lib
#if defined(__GLIBCXX__) || defined(_LIBCPP_VERSION) || defined(_MSVC_STL_VERSION)
#define asc_stl_lib_detail_has_host_std_lib() 1
#else
#define asc_stl_lib_detail_has_host_std_lib() 0
#endif
#endif  // asc_stl_lib_detail_has_host_std_lib

// std:: forward declarations

#if asc_stl_lib_detail_has_host_std_lib() && defined(_LIBCPP_VERSION)
#include <complex>
#elif asc_stl_lib_detail_has_host_std_lib()
namespace std {
template <class>
class complex;
}  // namespace std
#endif  // asc_stl_lib_detail_has_host_std_lib()

// asc::std:: forward declarations

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
class complex;

// __is_std_complex_v

template <class T>
inline constexpr bool __is_std_complex_v = false;
#if asc_stl_lib_detail_has_host_std_lib()
template <class T>
inline constexpr bool __is_std_complex_v<const T> = __is_std_complex_v<T>;
template <class T>
inline constexpr bool __is_std_complex_v<volatile T> = __is_std_complex_v<T>;
template <class T>
inline constexpr bool __is_std_complex_v<const volatile T> = __is_std_complex_v<T>;
template <class T>
inline constexpr bool __is_std_complex_v<::std::complex<T>> = true;
#endif  // asc_stl_lib_detail_has_host_std_lib()

// __is_asc_std_complex_v

template <class T>
inline constexpr bool __is_asc_std_complex_v = false;
template <class T>
inline constexpr bool __is_asc_std_complex_v<const T> = __is_asc_std_complex_v<T>;
template <class T>
inline constexpr bool __is_asc_std_complex_v<volatile T> = __is_asc_std_complex_v<T>;
template <class T>
inline constexpr bool __is_asc_std_complex_v<const volatile T> = __is_asc_std_complex_v<T>;
template <class T>
inline constexpr bool __is_asc_std_complex_v<complex<T>> = true;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_fwd_complex_h
