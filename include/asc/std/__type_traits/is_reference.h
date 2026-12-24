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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_reference_h
#define asc_stl_lib_guard_std_detail_type_traits_is_reference_h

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

#if asc_stl_lib_detail_has_builtin(__is_lvalue_reference)
#define asc_stl_lib_detail_builtin_is_lvalue_reference(...) __is_lvalue_reference(__VA_ARGS__)
#endif  // asc_stl_lib_detail_has_builtin(__is_lvalue_reference)

#if asc_stl_lib_detail_has_builtin(__is_rvalue_reference)
#define asc_stl_lib_detail_builtin_is_rvalue_reference(...) __is_rvalue_reference(__VA_ARGS__)
#endif  // asc_stl_lib_detail_has_builtin(__is_rvalue_reference)

#if asc_stl_lib_detail_has_builtin(__is_reference)
#define asc_stl_lib_detail_builtin_is_reference(...) __is_reference(__VA_ARGS__)
#endif  // asc_stl_lib_detail_has_builtin(__is_reference)

CANN_ASC_STL_BEGIN_NAMESPACE

#if defined(asc_stl_lib_detail_builtin_is_lvalue_reference) &&       \
    !defined(asc_stl_lib_detail_use_is_lvalue_reference_fallback) && \
    defined(asc_stl_lib_detail_builtin_is_rvalue_reference) &&       \
    !defined(asc_stl_lib_detail_use_is_rvalue_reference_fallback) && \
    defined(asc_stl_lib_detail_builtin_is_reference) && !defined(asc_stl_lib_detail_use_is_reference_fallback)

template <class _Tp>
struct is_lvalue_reference : bool_constant<asc_stl_lib_detail_builtin_is_lvalue_reference(_Tp)> {};

template <class _Tp>
struct is_rvalue_reference : bool_constant<asc_stl_lib_detail_builtin_is_rvalue_reference(_Tp)> {};

template <class _Tp>
struct is_reference : bool_constant<asc_stl_lib_detail_builtin_is_reference(_Tp)> {};

template <class _Tp>
inline constexpr bool is_lvalue_reference_v = asc_stl_lib_detail_builtin_is_lvalue_reference(_Tp);
template <class _Tp>
inline constexpr bool is_rvalue_reference_v = asc_stl_lib_detail_builtin_is_rvalue_reference(_Tp);
template <class _Tp>
inline constexpr bool is_reference_v = asc_stl_lib_detail_builtin_is_reference(_Tp);

#else

template <class _Tp>
inline constexpr bool is_lvalue_reference_v = false;
template <class _Tp>
inline constexpr bool is_lvalue_reference_v<_Tp&> = true;

template <class _Tp>
struct is_lvalue_reference : bool_constant<is_lvalue_reference_v<_Tp> > {};

template <class _Tp>
inline constexpr bool is_rvalue_reference_v = false;
template <class _Tp>
inline constexpr bool is_rvalue_reference_v<_Tp&&> = true;

template <class _Tp>
struct is_rvalue_reference : bool_constant<is_rvalue_reference_v<_Tp> > {};

template <class _Tp>
inline constexpr bool is_reference_v = false;
template <class _Tp>
inline constexpr bool is_reference_v<_Tp&> = true;
template <class _Tp>
inline constexpr bool is_reference_v<_Tp&&> = true;

template <class _Tp>
struct is_reference : bool_constant<is_reference_v<_Tp> > {};

#endif  // !asc_stl_lib_detail_builtin_is_lvalue_reference

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_reference_h
