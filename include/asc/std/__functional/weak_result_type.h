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

#ifndef asc_stl_lib_guard_std_detail_functional_weak_result_type_h
#define asc_stl_lib_guard_std_detail_functional_weak_result_type_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/void_t.h>
#include <asc/std/__utility/declval.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// Functor type adaptation: expose T's own result_type member to the host
// class when present.
template <class T, class = void>
inline constexpr bool __has_member_result_type = false;

template <class T>
inline constexpr bool __has_member_result_type<T, void_t<typename T::result_type>> = true;

template <class T, bool = __has_member_result_type<T>>
struct __weak_result_type_imp {};

template <class T>
struct __weak_result_type_imp<T, true> {
    using result_type = typename T::result_type;
};

template <class T>
struct __weak_result_type : __weak_result_type_imp<T> {};

template <class R, class... Args>
struct __weak_result_type<R(Args...)> {
    using result_type = R;
};

template <class R, class... Args>
struct __weak_result_type<R (&)(Args...)> : __weak_result_type<R(Args...)> {};

template <class R, class... Args>
struct __weak_result_type<R (*)(Args...)> : __weak_result_type<R(Args...)> {};

template <class R, class C, class... Args>
struct __weak_result_type<R (C::*)(Args...)> : __weak_result_type<R(Args...)> {};

template <class R, class C, class... Args>
struct __weak_result_type<R (C::*)(Args...) const> : __weak_result_type<R(Args...)> {};

template <class R, class C, class... Args>
struct __weak_result_type<R (C::*)(Args...) volatile> : __weak_result_type<R(Args...)> {};

template <class R, class C, class... Args>
struct __weak_result_type<R (C::*)(Args...) const volatile> : __weak_result_type<R(Args...)> {};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_functional_weak_result_type_h
