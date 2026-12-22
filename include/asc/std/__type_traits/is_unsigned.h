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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_unsigned_h
#define asc_stl_lib_guard_std_detail_type_traits_is_unsigned_h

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
#include <asc/std/__type_traits/is_arithmetic.h>
#include <asc/std/__type_traits/is_integral.h>

CANN_ASC_STL_BEGIN_NAMESPACE

#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__is_unsigned)

template <class T>
struct is_unsigned : bool_constant<__is_unsigned(T)> {};

template <class T>
inline constexpr bool is_unsigned_v = __is_unsigned(T);

#else

template <class T, bool = is_integral_v<T> >
inline constexpr bool __is_unsigned_helper_v = false;

template <class T>
inline constexpr bool __is_unsigned_helper_v<T, true> = T(0) < T(-1);

template <class T>
inline constexpr bool is_unsigned_v = is_arithmetic_v<T> && __is_unsigned_helper_v<T>;

template <class T>
struct is_unsigned : bool_constant<is_unsigned_v<T> > {};

#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_unsigned_h
