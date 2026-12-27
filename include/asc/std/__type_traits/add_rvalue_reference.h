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
#ifndef asc_stl_lib_guard_std_detail_type_traits_add_rvalue_reference_h
#define asc_stl_lib_guard_std_detail_type_traits_add_rvalue_reference_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/is_referenceable.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// Plain GCC host builds reject builtin traits on signature-dependent template
// parameters in function signatures, so use the library implementation; the
// Clang/CCE/BiSheng family (which defines __clang__) keeps the builtin fast path.
#if asc_stl_lib_detail_has_builtin(__add_rvalue_reference) && (!defined(__GNUC__) || defined(__clang__))

template <class T>
using add_rvalue_reference_t = __add_rvalue_reference(T);

#else

template <class T, bool = __asc_is_referenceable<T>::value>
struct __add_rvalue_reference_impl {
    using type = T;
};

template <class T>
struct __add_rvalue_reference_impl<T, true> {
    using type = T&&;
};

template <class T>
using add_rvalue_reference_t = typename __add_rvalue_reference_impl<T>::type;

#endif

template <class T>
struct add_rvalue_reference {
    using type = add_rvalue_reference_t<T>;
};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_add_rvalue_reference_h
