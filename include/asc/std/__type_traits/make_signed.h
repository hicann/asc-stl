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
#ifndef asc_stl_lib_guard_std_detail_type_traits_make_signed_h
#define asc_stl_lib_guard_std_detail_type_traits_make_signed_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/copy_cvref.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_enum.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/nat.h>
#include <asc/std/__type_traits/remove_cv.h>
#include <asc/std/__type_traits/type_list.h>

// <asc/__config> does not define asc_stl_lib_detail_has_int128; provide a
// minimal equivalent here, #ifndef-guarded against a future definition.
#ifndef asc_stl_lib_detail_has_int128
#if !defined(asc_stl_lib_disable_int128_support) && defined(__linux__) && defined(__SIZEOF_INT128__)
#define asc_stl_lib_detail_has_int128() 1
#else
#define asc_stl_lib_detail_has_int128() 0
#endif
#endif  // asc_stl_lib_detail_has_int128

CANN_ASC_STL_BEGIN_NAMESPACE

// Always use the type-list implementation: the compiler family provides no
// stable __make_signed builtin type transform, so host and device semantics
// stay identical, covering enums and the target-gated 128-bit extension.
using __signed_types = __type_list<signed char, signed short, signed int, signed long, signed long long
#if asc_stl_lib_detail_has_int128()
    ,
    __int128_t
#endif
    >;

template <class T, bool = is_integral_v<T> || is_enum_v<T>>
struct __make_signed_impl {};

template <class T>
struct __make_signed_impl<T, true> {
    struct __size_greater_equal_fn {
        template <class U>
        using __call = bool_constant<(sizeof(T) <= sizeof(U))>;
    };

    using type = __type_front<__type_find_if<__signed_types, __size_greater_equal_fn>>;
};

template <>
struct __make_signed_impl<bool, true> {};
template <>
struct __make_signed_impl<signed short, true> {
    using type = short;
};
template <>
struct __make_signed_impl<unsigned short, true> {
    using type = short;
};
template <>
struct __make_signed_impl<signed int, true> {
    using type = int;
};
template <>
struct __make_signed_impl<unsigned int, true> {
    using type = int;
};
template <>
struct __make_signed_impl<signed long, true> {
    using type = long;
};
template <>
struct __make_signed_impl<unsigned long, true> {
    using type = long;
};
template <>
struct __make_signed_impl<signed long long, true> {
    using type = long long;
};
template <>
struct __make_signed_impl<unsigned long long, true> {
    using type = long long;
};

#if asc_stl_lib_detail_has_int128()
template <>
struct __make_signed_impl<__int128_t, true> {
    using type = __int128_t;
};
template <>
struct __make_signed_impl<__uint128_t, true> {
    using type = __int128_t;
};
#endif  // asc_stl_lib_detail_has_int128()

// CCE aicore rejects a device function signature that expands the
// decltype(__apply_cvref<...>) detection of __copy_cvref_t, so the _t helper
// is routed through a class member instead of a pure alias chain.
template <class T>
struct __make_signed_result {
    using type = __copy_cvref_t<T, typename __make_signed_impl<remove_cv_t<T>>::type>;
};

template <class T>
using make_signed_t = typename __make_signed_result<T>::type;

template <class T>
struct make_signed {
    using type = make_signed_t<T>;
};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_make_signed_h
