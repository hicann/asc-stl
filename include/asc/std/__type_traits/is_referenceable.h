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

#ifndef asc_stl_lib_guard_std_detail_type_traits_is_referenceable_h
#define asc_stl_lib_guard_std_detail_type_traits_is_referenceable_h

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
#include <asc/std/__type_traits/is_same.h>

#if asc_stl_lib_detail_has_builtin(__is_referenceable)
#define asc_stl_lib_detail_builtin_is_referenceable(...) __is_referenceable(__VA_ARGS__)
#endif  // asc_stl_lib_detail_has_builtin(__is_referenceable)

CANN_ASC_STL_BEGIN_NAMESPACE

#if defined(asc_stl_lib_detail_builtin_is_referenceable) && !defined(asc_stl_lib_detail_use_is_referenceable_fallback)

template <class _Tp>
struct __asc_is_referenceable : public integral_constant<bool, asc_stl_lib_detail_builtin_is_referenceable(_Tp)> {};

#else
struct __asc_is_referenceable_impl {
    template <class _Tp>
    asc_stl_lib_host_device static _Tp& __test(int);
    template <class _Tp>
    static false_type __test(long);
};

template <class _Tp>
struct __asc_is_referenceable
    : integral_constant<bool, _IsNotSame<decltype(__asc_is_referenceable_impl::__test<_Tp>(0)), false_type>::value> {};
#endif  // defined(asc_stl_lib_detail_builtin_is_referenceable) &&
        // !defined(asc_stl_lib_detail_use_is_referenceable_fallback)

// Keep the legacy alias only where its spelling is available. Forcing the
// fallback implementation does not make a Clang builtin an identifier.
#if !defined(__clang__) || !defined(asc_stl_lib_detail_builtin_is_referenceable)
template <class _Tp>
using __is_referenceable = __asc_is_referenceable<_Tp>;
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_referenceable_h
