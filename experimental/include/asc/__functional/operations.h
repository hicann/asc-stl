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

#ifndef asc_stl_lib_experimental_functional_operations_h
#define asc_stl_lib_experimental_functional_operations_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/std/type_traits>
#include <asc/std/utility>

namespace asc {

struct always_false {
    template <class... Args>
    CANN_ASC_STL_HOST_DEVICE constexpr bool operator()(Args&&...) const noexcept
    {
        return false;
    }
};

struct always_true {
    template <class... Args>
    CANN_ASC_STL_HOST_DEVICE constexpr bool operator()(Args&&...) const noexcept
    {
        return true;
    }
};

namespace detail {

template <bool Maximum, class L, class R>
using comparison_t = decltype(static_cast<bool>(asc::std::declval<const asc::std::conditional_t<Maximum, L, R>&>() <
    asc::std::declval<const asc::std::conditional_t<Maximum, R, L>&>()));

template <bool Maximum, class L, class R>
CANN_ASC_STL_HOST_DEVICE constexpr bool take_right(const L& left, const R& right) noexcept(
    noexcept(static_cast<bool>(asc::std::declval<const asc::std::conditional_t<Maximum, L, R>&>() <
        asc::std::declval<const asc::std::conditional_t<Maximum, R, L>&>())))
{
    if constexpr (Maximum) {
        return static_cast<bool>(left < right);
    } else {
        return static_cast<bool>(right < left);
    }
}

template <class T, bool Maximum, class = void>
struct extremum {};

template <class T, bool Maximum>
struct extremum<T, Maximum, asc::std::void_t<comparison_t<Maximum, T, T>, decltype(T(asc::std::declval<const T&>()))>> {
    CANN_ASC_STL_HOST_DEVICE constexpr T operator()(const T& left, const T& right) const
        noexcept(noexcept(take_right<Maximum>(left, right)) && noexcept(T(left)))
    {
        return take_right<Maximum>(left, right) ? T(right) : T(left);
    }
};

template <bool Maximum>
struct extremum<void, Maximum, void> {
    using is_transparent = void;

    template <class L, class R, class Result = asc::std::common_type_t<asc::std::decay_t<L>, asc::std::decay_t<R>>,
        class = comparison_t<Maximum, asc::std::remove_reference_t<L>, asc::std::remove_reference_t<R>>,
        asc::std::enable_if_t<!asc::std::is_volatile_v<asc::std::remove_reference_t<L>> &&
                !asc::std::is_volatile_v<asc::std::remove_reference_t<R>> &&
                !asc::std::is_array_v<asc::std::remove_reference_t<L>> &&
                !asc::std::is_array_v<asc::std::remove_reference_t<R>> && asc::std::is_constructible_v<Result, L&&> &&
                asc::std::is_constructible_v<Result, R&&>,
            int> = 0>
    CANN_ASC_STL_HOST_DEVICE constexpr Result operator()(L&& left, R&& right) const
        noexcept(noexcept(take_right<Maximum>(left, right)) && noexcept(Result(static_cast<L&&>(left))) &&
            noexcept(Result(static_cast<R&&>(right))))
    {
        return take_right<Maximum>(left, right) ? Result(static_cast<R&&>(right)) : Result(static_cast<L&&>(left));
    }
};

}  // namespace detail

template <class T = void>
struct maximum : detail::extremum<T, true> {};

template <class T = void>
struct minimum : detail::extremum<T, false> {};

template <class T>
class equal_to_value {
    static_assert(
        asc::std::is_object_v<T> && asc::std::is_same_v<T, asc::std::remove_cv_t<T>> && !asc::std::is_array_v<T>,
        "equal_to_value stores an unqualified object");
    T value_;

public:
    equal_to_value() = delete;
    template <class U,
        asc::std::enable_if_t<
            !asc::std::is_same_v<asc::std::decay_t<U>, equal_to_value> && asc::std::is_constructible_v<T, U&&>, int> =
            0>
    CANN_ASC_STL_HOST_DEVICE constexpr explicit equal_to_value(U&& value) noexcept(
        asc::std::is_nothrow_constructible_v<T, U&&>)
        : value_(static_cast<U&&>(value))
    {}

    template <class U,
        class = decltype(static_cast<bool>(asc::std::declval<const U&>() == asc::std::declval<const T&>()))>
    CANN_ASC_STL_HOST_DEVICE constexpr bool operator()(const U& input) const
        noexcept(noexcept(static_cast<bool>(input == value_)))
    {
        return static_cast<bool>(input == value_);
    }
};

namespace detail {

template <class>
inline constexpr bool is_equal_to_value = false;
template <class T>
inline constexpr bool is_equal_to_value<equal_to_value<T>> = true;

}  // namespace detail

template <class T, asc::std::enable_if_t<!detail::is_equal_to_value<asc::std::decay_t<T>>, int> = 0>
CANN_ASC_STL_HOST_DEVICE equal_to_value(T&&) -> equal_to_value<asc::std::decay_t<T>>;

}  // namespace asc

#endif  // asc_stl_lib_experimental_functional_operations_h
