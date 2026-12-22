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

#ifndef asc_stl_lib_guard_detail_numeric_checked_operations_h
#define asc_stl_lib_guard_detail_numeric_checked_operations_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/__numeric/checked_arithmetic.h>
#include <asc/std/__type_traits/enable_if.h>

namespace asc {

template <class T>
CANN_ASC_STL_NODISCARD
    CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, ::asc::std::optional<T>>
    add_overflow(T left, T right) noexcept
{
    return ::asc::detail::numeric_add(left, right);
}

template <class T>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, bool>
add_overflow(T left, T right, T& result) noexcept
{
    const auto checked = ::asc::add_overflow(left, right);
    result = checked.value_or(T{});
    return !checked.has_value();
}

template <class T>
CANN_ASC_STL_NODISCARD
    CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, ::asc::std::optional<T>>
    sub_overflow(T left, T right) noexcept
{
    return ::asc::detail::numeric_sub(left, right);
}

template <class T>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, bool>
sub_overflow(T left, T right, T& result) noexcept
{
    const auto checked = ::asc::sub_overflow(left, right);
    result = checked.value_or(T{});
    return !checked.has_value();
}

template <class T>
CANN_ASC_STL_NODISCARD
    CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, ::asc::std::optional<T>>
    mul_overflow(T left, T right) noexcept
{
    return ::asc::detail::numeric_mul(left, right);
}

template <class T>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, bool>
mul_overflow(T left, T right, T& result) noexcept
{
    const auto checked = ::asc::mul_overflow(left, right);
    result = checked.value_or(T{});
    return !checked.has_value();
}

template <class T>
CANN_ASC_STL_NODISCARD
    CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, ::asc::std::optional<T>>
    div_overflow(T left, T right) noexcept
{
    return ::asc::detail::numeric_div(left, right);
}

template <class T>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<detail::numeric_integer<T>::value, bool>
div_overflow(T left, T right, T& result) noexcept
{
    const auto checked = ::asc::div_overflow(left, right);
    result = checked.value_or(T{});
    return !checked.has_value();
}

template <class To, class From>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr ::asc::std::enable_if_t<
    detail::numeric_integer<To>::value && detail::numeric_integer<From>::value, ::asc::std::optional<To>>
overflow_cast(From value) noexcept
{
    return ::asc::detail::numeric_cast<To>(value);
}

}  // namespace asc

#endif  // asc_stl_lib_guard_detail_numeric_checked_operations_h
