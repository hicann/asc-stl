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

#ifndef asc_stl_lib_guard_std_detail_optional_make_optional_h
#define asc_stl_lib_guard_std_detail_optional_make_optional_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__optional/optional.h>
#include <asc/std/__type_traits/decay.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_reference.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/in_place.h>

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#include <initializer_list>
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
CANN_ASC_STL_API constexpr optional<decay_t<T>> make_optional(T&& value)
{
    return optional<decay_t<T>>(::asc::std::forward<T>(value));  // NOLINT(build/include_what_you_use)
}
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
template <class T, class... Args>
CANN_ASC_STL_API constexpr optional<T> make_optional(Args&&... args)
{
    return optional<T>(in_place, ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
}
#endif
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
template <class T, class U, class... Args, enable_if_t<!is_reference_v<T>, int> = 0>
CANN_ASC_STL_API constexpr optional<T> make_optional(::std::initializer_list<U> il, Args&&... args)
{
    return optional<T>(in_place, il, ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
}
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_optional_make_optional_h
