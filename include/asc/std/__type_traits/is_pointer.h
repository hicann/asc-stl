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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_pointer_h
#define asc_stl_lib_guard_std_detail_type_traits_is_pointer_h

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

CANN_ASC_STL_BEGIN_NAMESPACE

// CCE uses the portable path because host headers can shadow the builtin.
// Clang also misparses a direct builtin call in a base specifier after
// libstdc++ declares std::__is_pointer. Form the base from is_pointer_v.
#if asc_stl_lib_detail_has_builtin(__is_pointer) && !defined(asc_stl_lib_detail_use_is_pointer_fallback) && \
    !asc_stl_lib_detail_compiler_cce

template <class T>
inline constexpr bool is_pointer_v = __is_pointer(T);

#else

template <class T>
inline constexpr bool __is_pointer_helper_v = false;

template <class T>
inline constexpr bool __is_pointer_helper_v<T*> = true;

template <class T>
inline constexpr bool is_pointer_v = __is_pointer_helper_v<asc::std::remove_cv_t<T>>;

#endif

template <class T>
struct is_pointer : bool_constant<is_pointer_v<T>> {};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_pointer_h
