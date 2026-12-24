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
#ifndef asc_stl_lib_guard_std_detail_fwd_array_h
#define asc_stl_lib_guard_std_detail_fwd_array_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/cstddef>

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
#include <array>
#elif asc_stl_lib_detail_has_host_std_lib()
namespace std {
template <class, ::size_t>
struct array;
}  // namespace std
#endif  // asc_stl_lib_detail_has_host_std_lib()

// asc::std:: forward declarations

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T, size_t Size>
struct array;

template <class T>
inline constexpr bool __is_asc_std_array_v = false;

template <class T, size_t Size>
inline constexpr bool __is_asc_std_array_v<array<T, Size>> = true;

#if asc_stl_lib_detail_has_host_std_lib()
template <class T>
inline constexpr bool __is_std_array_v = false;

template <class T, ::size_t Size>
inline constexpr bool __is_std_array_v<::std::array<T, Size>> = true;
#endif  // asc_stl_lib_detail_has_host_std_lib()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_fwd_array_h
