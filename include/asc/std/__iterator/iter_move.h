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

#ifndef asc_stl_lib_guard_std_detail_iterator_iter_move_h
#define asc_stl_lib_guard_std_detail_iterator_iter_move_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/class_or_enum.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_reference.h>
#include <asc/std/__type_traits/remove_cvref.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace __iter_move_detail {

void iter_move();

template <class T, class = void>
struct __has_adl_iter_move : false_type {};

// An ADL-found iter_move counts as a customization point only when
// remove_cvref_t<T> is a class/union/enum type; the associated namespaces of
// scalar types contain no candidates, so those stay on the dereference
// dispatch path.
template <class T>
struct __has_adl_iter_move<T,
    void_t<decltype(iter_move(::asc::std::declval<T>())), enable_if_t<__class_or_enum<remove_cvref_t<T>>>>>
    : true_type {};

template <class T, bool = is_lvalue_reference_v<decltype(*::asc::std::declval<T>())>>
struct __deref_move;

template <class T>
struct __deref_move<T, true> {
    CANN_ASC_STL_API static constexpr auto call(T&& value) noexcept(noexcept(
        ::asc::std::move(*::asc::std::forward<T>(value)))) -> decltype(::asc::std::move(*::asc::std::forward<T>(value)))
    {
        return ::asc::std::move(*::asc::std::forward<T>(value));
    }
};

template <class T>
struct __deref_move<T, false> {
    CANN_ASC_STL_API static constexpr auto call(T&& value) noexcept(
        noexcept(*::asc::std::forward<T>(value))) -> decltype(*::asc::std::forward<T>(value))
    {
        return *::asc::std::forward<T>(value);
    }
};

// Adaptors specialize this fallback to forward iter_move to their base.
// A free iter_move in this namespace would collide with the customization-point object.
template <class T, class Iterator = remove_cvref_t<T>, class = void>
struct __fallback_move : __deref_move<T> {};

template <class T, bool = __has_adl_iter_move<T&&>::value, class = void>
struct __dispatch {};

template <class T>
struct __dispatch<T, true> {
    CANN_ASC_STL_API static constexpr auto call(T&& value) noexcept(
        noexcept(iter_move(::asc::std::forward<T>(value)))) -> decltype(iter_move(::asc::std::forward<T>(value)))
    {
        return iter_move(::asc::std::forward<T>(value));
    }
};

template <class T>
struct __dispatch<T, false, void_t<decltype(*::asc::std::declval<T&&>())>> {
    CANN_ASC_STL_API static constexpr auto call(T&& value) noexcept(noexcept(__fallback_move<T&&>::call(
        ::asc::std::forward<T>(value)))) -> decltype(__fallback_move<T&&>::call(::asc::std::forward<T>(value)))
    {
        return __fallback_move<T&&>::call(::asc::std::forward<T>(value));
    }
};

struct __fn {
    template <class T>
    CANN_ASC_STL_API constexpr auto operator()(T&& value) const noexcept(noexcept(__dispatch<T>::call(
        ::asc::std::forward<T>(value)))) -> decltype(__dispatch<T>::call(::asc::std::forward<T>(value)))
    {
        return __dispatch<T>::call(::asc::std::forward<T>(value));  // NOLINT(build/include_what_you_use)
    }
};

}  // namespace __iter_move_detail

inline constexpr __iter_move_detail::__fn iter_move{};

template <class T>
using iter_rvalue_reference_t = decltype(iter_move(::asc::std::declval<T&>()));

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_iterator_iter_move_h
