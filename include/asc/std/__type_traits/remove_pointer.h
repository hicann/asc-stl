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

#ifndef asc_stl_lib_guard_std_detail_type_traits_remove_pointer_h
#define asc_stl_lib_guard_std_detail_type_traits_remove_pointer_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

// Builtin hook for the __remove_pointer type transform: use the compiler's
// __remove_pointer when available.
#if !defined(asc_stl_lib_detail_builtin_remove_pointer)
#if asc_stl_lib_detail_has_builtin(__remove_pointer)
#define asc_stl_lib_detail_builtin_remove_pointer(...) __remove_pointer(__VA_ARGS__)
#endif
#endif  // asc_stl_lib_detail_builtin_remove_pointer

CANN_ASC_STL_BEGIN_NAMESPACE

#if defined(asc_stl_lib_detail_builtin_remove_pointer) && !defined(asc_stl_lib_detail_use_remove_pointer_fallback)

template <class T>
struct remove_pointer {
    using type = asc_stl_lib_detail_builtin_remove_pointer(T);
};

template <class T>
using remove_pointer_t = asc_stl_lib_detail_builtin_remove_pointer(T);

#else

template <class T>
struct remove_pointer {
    using type = T;
};
template <class T>
struct remove_pointer<T*> {
    using type = T;
};
template <class T>
struct remove_pointer<T* const> {
    using type = T;
};
template <class T>
struct remove_pointer<T* volatile> {
    using type = T;
};
template <class T>
struct remove_pointer<T* const volatile> {
    using type = T;
};

template <class T>
using remove_pointer_t = typename remove_pointer<T>::type;

#endif  // defined(asc_stl_lib_detail_builtin_remove_pointer) &&
        // !defined(asc_stl_lib_detail_use_remove_pointer_fallback)

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_remove_pointer_h
