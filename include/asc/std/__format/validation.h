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

#ifndef asc_stl_lib_guard_std_detail_format_validation_h
#define asc_stl_lib_guard_std_detail_format_validation_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/remove_cvref.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace __format_detail {
template <class T>
struct __is_format_char8 : false_type {};
#if CANN_ASC_STL_DETAIL_HAS_CHAR8_T()
template <>
struct __is_format_char8<char8_t> : true_type {};
#endif

// Value-domain predicate of the registered format subset, composed from the
// project type traits instead of local replicas. The integer presentations
// (d/x/X/o/b) accept the standard integer types up to 64 bits: bool and
// (narrow) char keep their dedicated presentations through the write_argument
// overloads, the character-sized integer types (wchar_t, char8_t, char16_t,
// char32_t) are outside the registered domain, and 128-bit integers are
// rejected because the digit buffers are sized for 64-bit magnitudes.
template <class T>
struct is_format_integer
    : bool_constant<is_integral_v<remove_cvref_t<T>> && !is_same_v<remove_cvref_t<T>, bool> &&
          !is_same_v<remove_cvref_t<T>, char> && !is_same_v<remove_cvref_t<T>, wchar_t> &&
          !__is_format_char8<remove_cvref_t<T>>::value && !is_same_v<remove_cvref_t<T>, char16_t> &&
          !is_same_v<remove_cvref_t<T>, char32_t> && sizeof(remove_cvref_t<T>) <= 8> {};
}  // namespace __format_detail

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_format_validation_h
