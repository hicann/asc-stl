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

#ifndef asc_stl_lib_guard_std_detail_type_traits_is_non_narrowing_convertible_h
#define asc_stl_lib_guard_std_detail_type_traits_is_non_narrowing_convertible_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

// Layering decision, recorded for maintainers: the non-narrowing probe lives
// in asc::std::__asc_internal (reserved name, inside the library namespace).
// asc::std::complex consumes it through unqualified __asc_internal:: lookup
// from inside asc::std, which resolves to this header. The historical dev
// tree spells the namespace at global scope; that placement is to be aligned
// to this one by the platform owners (dev tree is not edited here).
namespace __asc_internal {

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
// Ranked-probe declval: no variadic catch-all, so both Host compilers and CCE
// aicore parsing accept the detection. In device translation units the probe
// declarations carry the host-device annotation, otherwise referencing them
// from aicore code (complex<T>'s converting constructor is HD-ALL) would be
// rejected or undefined by the CCE device parser.
template <class T>
CANN_ASC_STL_HOST_DEVICE T&& __asc_declval(int);
template <class T>
CANN_ASC_STL_HOST_DEVICE T __asc_declval(long);
template <class T>
CANN_ASC_STL_HOST_DEVICE decltype(__asc_internal::__asc_declval<T>(0)) __asc_declval() noexcept;

// Accepts any implicitly convertible argument.
template <class T>
CANN_ASC_STL_HOST_DEVICE void __asc_accepts_implicit_conversion(T) noexcept;
#else   // ^^^ device compilation ^^^ / vvv host compilation
// Ranked-probe declval: no variadic catch-all, so both Host compilers and CCE
// aicore parsing accept the detection.
template <class T>
T&& __asc_declval(int);
template <class T>
T __asc_declval(long);
template <class T>
decltype(__asc_internal::__asc_declval<T>(0)) __asc_declval() noexcept;

// Accepts any implicitly convertible argument.
template <class T>
void __asc_accepts_implicit_conversion(T) noexcept;
#endif  // device compilation

template <class...>
using __asc_void_t = void;

template <class To, class From, class = void>
struct __is_non_narrowing_convertible {
    static constexpr bool value = false;
};

// Braced initialization of the destination rejects narrowing arithmetic
// conversions, so a viable implicit conversion plus a viable braced
// initialization together prove a non-narrowing conversion.
template <class To, class From>
struct __is_non_narrowing_convertible<To, From,
    __asc_void_t<decltype(__asc_internal::__asc_accepts_implicit_conversion<To>(__asc_internal::__asc_declval<From>())),
        decltype(To{__asc_internal::__asc_declval<From>()})>> {
    static constexpr bool value = true;
};

}  // namespace __asc_internal

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_non_narrowing_convertible_h
