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

#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__is_referenceable)
#define CANN_ASC_STL_DETAIL_BUILTIN_IS_REFERENCEABLE(...) __is_referenceable(__VA_ARGS__)
#endif  // CANN_ASC_STL_DETAIL_HAS_BUILTIN(__is_referenceable)

CANN_ASC_STL_BEGIN_NAMESPACE

#if defined(CANN_ASC_STL_DETAIL_BUILTIN_IS_REFERENCEABLE) && !defined(CANN_ASC_STL_DETAIL_USE_IS_REFERENCEABLE_FALLBACK)

template <class _Tp>
struct __asc_is_referenceable : public integral_constant<bool, CANN_ASC_STL_DETAIL_BUILTIN_IS_REFERENCEABLE(_Tp)> {};

#else
struct __asc_is_referenceable_impl {
    template <class _Tp>
    CANN_ASC_STL_HOST_DEVICE static _Tp& __test(int);
    template <class _Tp>
    static false_type __test(long);
};

template <class _Tp>
struct __asc_is_referenceable
    : integral_constant<bool, _IsNotSame<decltype(__asc_is_referenceable_impl::__test<_Tp>(0)), false_type>::value> {};
#endif  // defined(CANN_ASC_STL_DETAIL_BUILTIN_IS_REFERENCEABLE) &&
        // !defined(CANN_ASC_STL_DETAIL_USE_IS_REFERENCEABLE_FALLBACK)

// Old name kept for compatibility with existing consumers.
template <class _Tp>
using __is_referenceable = __asc_is_referenceable<_Tp>;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_referenceable_h
