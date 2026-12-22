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

#ifndef asc_stl_lib_guard_std_detail_type_traits_integral_constant_like_h
#define asc_stl_lib_guard_std_detail_type_traits_integral_constant_like_h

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
#include <asc/std/__concepts/convertible_to.h>
#include <asc/std/__concepts/equality_comparable.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_convertible.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/remove_cvref.h>
#include <asc/std/__type_traits/remove_reference.h>
#include <asc/std/__type_traits/void_t.h>
#include <asc/std/__utility/declval.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T, class U>
inline constexpr bool __integral_constant_like_convertible = convertible_to<T, U>;
template <class T, class U>
inline constexpr bool __integral_constant_like_eq_comparable = equality_comparable_with<T, U>;

template <class _Tp, class = void>
inline constexpr bool __integral_constant_like_impl = false;

template <class _Tp>
inline constexpr bool __integral_constant_like_impl<_Tp,
    void_t<decltype(_Tp::value), typename bool_constant<(_Tp() == _Tp::value)>::type,
        typename bool_constant<(static_cast<decltype(_Tp::value)>(_Tp()) == _Tp::value)>::type>> =
    is_integral_v<remove_cvref_t<decltype(_Tp::value)>> && !is_same_v<bool, remove_cvref_t<decltype(_Tp::value)>> &&
    __integral_constant_like_convertible<_Tp, decltype(_Tp::value)> &&
    __integral_constant_like_eq_comparable<_Tp, decltype(_Tp::value)>;

template <class _Tp>
CANN_ASC_STL_DETAIL_CONCEPT __integral_constant_like = __integral_constant_like_impl<_Tp>;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_integral_constant_like_h
