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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_nothrow_copy_constructible_h
#define asc_stl_lib_guard_std_detail_type_traits_is_nothrow_copy_constructible_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/add_const.h>
#include <asc/std/__type_traits/add_lvalue_reference.h>
#include <asc/std/__type_traits/is_nothrow_constructible.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class Tp>
struct is_nothrow_copy_constructible
    : public is_nothrow_constructible<Tp, add_lvalue_reference_t<typename add_const<Tp>::type>> {};

template <class Tp>
inline constexpr bool is_nothrow_copy_constructible_v = is_nothrow_copy_constructible<Tp>::value;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_nothrow_copy_constructible_h
