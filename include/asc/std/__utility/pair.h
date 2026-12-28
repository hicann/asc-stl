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

#ifndef asc_stl_lib_guard_std_detail_utility_pair_h
#define asc_stl_lib_guard_std_detail_utility_pair_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__compare/ordering.h>
#include <asc/std/__concepts/boolean_testable.h>
#include <asc/std/__concepts/totally_ordered.h>
#include <asc/std/__cstddef/types.h>
#include <asc/std/__functional/unwrap_ref.h>
#include <asc/std/__fwd/get.h>
#include <asc/std/__fwd/pair.h>
#include <asc/std/__fwd/subrange.h>
#include <asc/std/__fwd/tuple.h>
#include <asc/std/__tuple/sfinae_helpers.h>
#include <asc/std/__tuple/tuple_constraints.h>
#include <asc/std/__tuple/tuple_element.h>
#include <asc/std/__tuple/tuple_indices.h>
#include <asc/std/__tuple/tuple_like.h>
#include <asc/std/__tuple/tuple_size.h>
#include <asc/std/__type_traits/common_reference.h>
#include <asc/std/__type_traits/conditional.h>
#include <asc/std/__type_traits/decay.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_arithmetic.h>
#include <asc/std/__type_traits/is_assignable.h>
#include <asc/std/__type_traits/is_constructible.h>
#include <asc/std/__type_traits/is_convertible.h>
#include <asc/std/__type_traits/is_copy_assignable.h>
#include <asc/std/__type_traits/is_default_constructible.h>
#include <asc/std/__type_traits/is_floating_point.h>
#include <asc/std/__type_traits/is_implicitly_default_constructible.h>
#include <asc/std/__type_traits/is_move_assignable.h>
#include <asc/std/__type_traits/is_nothrow_assignable.h>
#include <asc/std/__type_traits/is_nothrow_constructible.h>
#include <asc/std/__type_traits/is_nothrow_copy_assignable.h>
#include <asc/std/__type_traits/is_nothrow_copy_constructible.h>
#include <asc/std/__type_traits/is_nothrow_default_constructible.h>
#include <asc/std/__type_traits/is_nothrow_move_assignable.h>
#include <asc/std/__type_traits/is_nothrow_move_constructible.h>
#include <asc/std/__type_traits/is_pointer.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/is_swappable.h>
#include <asc/std/__type_traits/make_const_lvalue_ref.h>
#include <asc/std/__type_traits/nat.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/piecewise_construct.h>
#include <asc/std/__utility/swap.h>

#if asc_stl_lib_detail_has_three_way_comparison() && !asc_stl_lib_detail_device_compilation()
#if __has_include(<compare>)
#include <compare>
#endif
#endif

asc_stl_lib_begin_namespace

template <class T>
struct __is_pair : false_type {};
template <class T1, class T2>
struct __is_pair<pair<T1, T2>> : true_type {};

template <class T>
inline constexpr bool __use_pair_like_overload =
    __tuple_like_ext<T> && !__is_pair<T>::value && !__is_asc_std_ranges_subrange_v<T>;

template <class T1, class T2>
struct pair {
    using first_type = T1;
    using second_type = T2;

    T1 first;
    T2 second;

    template <class U1 = T1, class U2 = T2,
        enable_if_t<is_default_constructible_v<U1> && is_default_constructible_v<U2> &&
                __is_implicitly_default_constructible<U1>::value && __is_implicitly_default_constructible<U2>::value,
            int> = 0>
    asc_stl_lib_api constexpr pair() noexcept(
        is_nothrow_default_constructible_v<T1> && is_nothrow_default_constructible_v<T2>)
        : first(), second()
    {}

    template <class U1 = T1, class U2 = T2,
        enable_if_t<is_default_constructible_v<U1> && is_default_constructible_v<U2> &&
                !(__is_implicitly_default_constructible<U1>::value && __is_implicitly_default_constructible<U2>::value),
            long> = 0>
    asc_stl_lib_api explicit constexpr pair() noexcept(
        is_nothrow_default_constructible_v<T1> && is_nothrow_default_constructible_v<T2>)
        : first(), second()
    {}

    pair(const pair&) = default;
    pair(pair&&) = default;
    // Reference members assign through their bindings. A defaulted assignment
    // would be deleted even when both referred-to objects are assignable.
    asc_stl_lib_api constexpr pair& operator=(
        conditional_t<is_copy_assignable_v<T1> && is_copy_assignable_v<T2>, const pair&, const __nat&>
            other) noexcept(is_nothrow_copy_assignable_v<T1> && is_nothrow_copy_assignable_v<T2>)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
    asc_stl_lib_api constexpr pair&
    operator=(conditional_t<is_move_assignable_v<T1> && is_move_assignable_v<T2>, pair&&, __nat&&> other) noexcept(
        is_nothrow_move_assignable_v<T1> && is_nothrow_move_assignable_v<T2>)
    {
        first = ::asc::std::forward<T1>(other.first);
        second = ::asc::std::forward<T2>(other.second);
        return *this;
    }

    template <class U1 = T1, class U2 = T2,
        enable_if_t<is_constructible_v<T1, U1&&> && is_constructible_v<T2, U2&&> && is_convertible_v<U1&&, T1> &&
                is_convertible_v<U2&&, T2>,
            int> = 0>
    asc_stl_lib_api constexpr pair(U1&& left, U2&& right) noexcept(
        is_nothrow_constructible_v<T1, U1&&> && is_nothrow_constructible_v<T2, U2&&>)
        : first(::asc::std::forward<U1>(left)), second(::asc::std::forward<U2>(right))
    {}

    template <class U1, class U2,
        enable_if_t<is_constructible_v<T1, U1&&> && is_constructible_v<T2, U2&&> &&
                !(is_convertible_v<U1&&, T1> && is_convertible_v<U2&&, T2>),
            long> = 0>
    asc_stl_lib_api explicit constexpr pair(U1&& left, U2&& right) noexcept(
        is_nothrow_constructible_v<T1, U1&&> && is_nothrow_constructible_v<T2, U2&&>)
        : first(::asc::std::forward<U1>(left)), second(::asc::std::forward<U2>(right))
    {}

    template <class U1, class U2, enable_if_t<is_constructible_v<T1, U1&> && is_constructible_v<T2, U2&>, int> = 0>
    asc_stl_lib_api constexpr pair(pair<U1, U2>& other) noexcept(
        is_nothrow_constructible_v<T1, U1&> && is_nothrow_constructible_v<T2, U2&>)
        : first(other.first), second(other.second)
    {}

    template <class U1, class U2,
        enable_if_t<is_constructible_v<T1, const U1&&> && is_constructible_v<T2, const U2&&>, int> = 0>
    asc_stl_lib_api constexpr pair(const pair<U1, U2>&& other) noexcept(
        is_nothrow_constructible_v<T1, const U1&&> && is_nothrow_constructible_v<T2, const U2&&>)
        : first(::asc::std::forward<const U1>(other.first)), second(::asc::std::forward<const U2>(other.second))
    {}

    template <class PairLike, enable_if_t<__use_pair_like_overload<remove_cvref_t<PairLike>>, int> = 0,
        enable_if_t<is_constructible_v<T1, decltype(::asc::std::__adl_get<0>(::asc::std::declval<PairLike>()))> &&
                is_constructible_v<T2, decltype(::asc::std::__adl_get<1>(::asc::std::declval<PairLike>()))>,
            int> = 0>
    asc_stl_lib_api constexpr pair(PairLike&& other) noexcept(
        is_nothrow_constructible_v<T1, decltype(::asc::std::__adl_get<0>(::asc::std::declval<PairLike>()))> &&
        is_nothrow_constructible_v<T2, decltype(::asc::std::__adl_get<1>(::asc::std::declval<PairLike>()))>)
        : first(::asc::std::__adl_get<0>(::asc::std::forward<PairLike>(other))),
          second(::asc::std::__adl_get<1>(::asc::std::forward<PairLike>(other)))
    {}

    template <class U1, class U2,
        enable_if_t<is_constructible_v<T1, const U1&> && is_constructible_v<T2, const U2&>, int> = 0>
    asc_stl_lib_api constexpr pair(const pair<U1, U2>& other) noexcept(
        is_nothrow_constructible_v<T1, const U1&> && is_nothrow_constructible_v<T2, const U2&>)
        : first(other.first), second(other.second)
    {}

    template <class U1, class U2, enable_if_t<is_constructible_v<T1, U1&&> && is_constructible_v<T2, U2&&>, int> = 0>
    asc_stl_lib_api constexpr pair(pair<U1, U2>&& other) noexcept(
        is_nothrow_constructible_v<T1, U1&&> && is_nothrow_constructible_v<T2, U2&&>)
        : first(::asc::std::forward<U1>(other.first)), second(::asc::std::forward<U2>(other.second))
    {}

    template <class... Args1, class... Args2>
    asc_stl_lib_api constexpr pair(piecewise_construct_t, tuple<Args1...> left, tuple<Args2...> right) noexcept(
        is_nothrow_constructible_v<T1, Args1...> && is_nothrow_constructible_v<T2, Args2...>)
        : pair(piecewise_construct, ::asc::std::move(left), ::asc::std::move(right),
              make_index_sequence<sizeof...(Args1)>{}, make_index_sequence<sizeof...(Args2)>{})
    {}

    template <class U1, class U2,
        enable_if_t<is_assignable_v<T1&, const U1&> && is_assignable_v<T2&, const U2&>, int> = 0>
    asc_stl_lib_api constexpr pair& operator=(const pair<U1, U2>& other) noexcept(
        is_nothrow_assignable_v<T1&, const U1&> && is_nothrow_assignable_v<T2&, const U2&>)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    template <class U1, class U2, enable_if_t<is_assignable_v<T1&, U1> && is_assignable_v<T2&, U2>, int> = 0>
    asc_stl_lib_api constexpr pair& operator=(pair<U1, U2>&& other) noexcept(
        is_nothrow_assignable_v<T1&, U1> && is_nothrow_assignable_v<T2&, U2>)
    {
        first = ::asc::std::forward<U1>(other.first);
        second = ::asc::std::forward<U2>(other.second);
        return *this;
    }

    template <class U1, class U2,
        enable_if_t<is_assignable_v<const T1&, const U1&> && is_assignable_v<const T2&, const U2&>, int> = 0>
    asc_stl_lib_api constexpr const pair& operator=(const pair<U1, U2>& other) const
        noexcept(is_nothrow_assignable_v<const T1&, const U1&> && is_nothrow_assignable_v<const T2&, const U2&>)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    template <class U1, class U2,
        enable_if_t<is_assignable_v<const T1&, U1> && is_assignable_v<const T2&, U2>, int> = 0>
    asc_stl_lib_api constexpr const pair& operator=(pair<U1, U2>&& other) const
        noexcept(is_nothrow_assignable_v<const T1&, U1> && is_nothrow_assignable_v<const T2&, U2>)
    {
        first = ::asc::std::forward<U1>(other.first);
        second = ::asc::std::forward<U2>(other.second);
        return *this;
    }

    template <class PairLike, enable_if_t<__use_pair_like_overload<remove_cvref_t<PairLike>>, int> = 0,
        enable_if_t<is_assignable_v<T1&, decltype(::asc::std::__adl_get<0>(::asc::std::declval<PairLike>()))> &&
                is_assignable_v<T2&, decltype(::asc::std::__adl_get<1>(::asc::std::declval<PairLike>()))>,
            int> = 0>
    asc_stl_lib_api constexpr pair& operator=(PairLike&& other)
    {
        first = ::asc::std::__adl_get<0>(::asc::std::forward<PairLike>(other));
        second = ::asc::std::__adl_get<1>(::asc::std::forward<PairLike>(other));
        return *this;
    }

    asc_stl_lib_api constexpr void swap(pair& other) noexcept(is_nothrow_swappable_v<T1> && is_nothrow_swappable_v<T2>)
    {
        using ::asc::std::swap;
        swap(first, other.first);
        swap(second, other.second);
    }

private:
    template <class... Args1, class... Args2, size_t... I1, size_t... I2>
    asc_stl_lib_api constexpr pair(piecewise_construct_t,
        tuple<Args1...>&& left,                          // NOLINT(build/include_what_you_use)
        tuple<Args2...>&& right, index_sequence<I1...>,  // NOLINT(build/include_what_you_use)
        index_sequence<I2...>)
        : first(::asc::std::get<I1>(::asc::std::move(left))...), second(::asc::std::get<I2>(::asc::std::move(right))...)
    {}
};

template <class T1, class T2, enable_if_t<is_swappable_v<T1> && is_swappable_v<T2>, int> = 0>
asc_stl_lib_api constexpr void swap(pair<T1, T2>& left, pair<T1, T2>& right) noexcept(noexcept(left.swap(right)))
{
    left.swap(right);
}

template <class T1, class T2>
pair(T1, T2) -> pair<T1, T2>;

template <class T1, class T2>
asc_stl_lib_api constexpr pair<__unwrap_ref_decay_t<T1>, __unwrap_ref_decay_t<T2>> make_pair(T1&& left, T2&& right)
{
    return {::asc::std::forward<T1>(left), ::asc::std::forward<T2>(right)};
}

#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
namespace __pair_compare {
#if !asc_stl_lib_detail_device_compilation() && defined(__cpp_lib_three_way_comparison)
namespace category = ::std;
#else
namespace category = ::asc::std;
#endif

template <class T>
concept __equal = requires(const T& a, const T& b) {
    { a == b } -> __boolean_testable;
};

template <class T>
concept __less = requires(__make_const_lvalue_ref<T> a, __make_const_lvalue_ref<T> b) {
    { a < b } -> __boolean_testable;
};

template <class R>
concept __ordering = is_same_v<R, strong_ordering> || is_same_v<R, weak_ordering> || is_same_v<R, partial_ordering> ||
    is_same_v<R, category::strong_ordering> || is_same_v<R, category::weak_ordering> ||
    is_same_v<R, category::partial_ordering>;

template <class T>
concept __direct = totally_ordered<T> && requires(const T& a, const T& b) {
    { a <=> b } -> __ordering;
};

template <class T>
asc_stl_lib_api constexpr bool __nothrow() noexcept
{
    if constexpr (__direct<T>) {
        return noexcept(::asc::std::declval<const T&>() <=> ::asc::std::declval<const T&>());
    } else {
        return noexcept(static_cast<bool>(::asc::std::declval<const T&>() < ::asc::std::declval<const T&>()));
    }
}

// Normalize ASC and native categories before selecting the weaker of the two.
template <class R>
asc_stl_lib_api constexpr auto __normalize(R value) noexcept
{
    if constexpr (is_same_v<R, category::strong_ordering> || is_same_v<R, category::weak_ordering> ||
        is_same_v<R, category::partial_ordering>) {
        return value;
    } else if constexpr (is_same_v<R, partial_ordering>) {
        using result = category::partial_ordering;
        if (value == 0)
            return result::equivalent;
        return value < 0 ? result::less : value > 0 ? result::greater : result::unordered;
    } else {
        using result = conditional_t<is_same_v<R, strong_ordering>, category::strong_ordering, category::weak_ordering>;
        return value < 0 ? result::less : value > 0 ? result::greater : result::equivalent;
    }
}

template <class T>
    requires __less<T>
asc_stl_lib_api constexpr auto __synth(const T& a, const T& b) noexcept(__nothrow<T>())
{
    if constexpr (__direct<T>) {
        return __pair_compare::__normalize(a <=> b);
    } else {
        // Device arithmetic needs library categories. For a user type with only
        // operator<, equivalence is determined solely by the two directions of <.
        using total =
            conditional_t<is_arithmetic_v<T> || is_pointer_v<T>, category::strong_ordering, category::weak_ordering>;
        using result = conditional_t<is_floating_point_v<T>, category::partial_ordering, total>;
        if (a < b)
            return result::less;
        if (b < a)
            return result::greater;
        if constexpr (is_floating_point_v<T>) {
            if (!(a == b))
                return result::unordered;
        }
        return result::equivalent;
    }
}
}  // namespace __pair_compare

template <class T1, class T2>
    requires __pair_compare::__less<T1> && __pair_compare::__less<T2>
asc_stl_lib_api constexpr auto operator<=>(const pair<T1, T2>& left, const pair<T1, T2>& right) noexcept(
    noexcept(__pair_compare::__synth(left.first, right.first)) &&
    noexcept(__pair_compare::__synth(left.second, right.second)))
{
    const auto first = __pair_compare::__synth(left.first, right.first);
    using result = decltype(true ? __pair_compare::__synth(left.first, right.first) :
                                   __pair_compare::__synth(left.second, right.second));
    // Only equivalent first elements allow the second comparison.
    if (first != 0)
        return static_cast<result>(first);
    return static_cast<result>(__pair_compare::__synth(left.second, right.second));
}
#endif

template <class T1, class T2>
#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
    requires __pair_compare::__equal<T1> && __pair_compare::__equal<T2>
#endif
asc_stl_lib_api constexpr bool operator==(const pair<T1, T2>& left, const pair<T1, T2>& right) noexcept(
    noexcept(left.first == right.first && left.second == right.second))
{
    return left.first == right.first && left.second == right.second;
}

template <class T1, class T2>
#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
    requires __pair_compare::__equal<T1> && __pair_compare::__equal<T2>
#endif
asc_stl_lib_api constexpr bool operator!=(const pair<T1, T2>& left, const pair<T1, T2>& right)
#if asc_stl_lib_detail_has_cxx20()
    noexcept(noexcept(!(left == right)))
#endif
{
    return !(left == right);
}

#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
template <class T1, class T2>
    requires __pair_compare::__less<T1> && __pair_compare::__less<T2>
asc_stl_lib_api constexpr bool operator<(const pair<T1, T2>& left, const pair<T1, T2>& right) noexcept(
    noexcept(left <=> right))
{
    return (left <=> right) < 0;
}

template <class T1, class T2>
    requires __pair_compare::__less<T1> && __pair_compare::__less<T2>
asc_stl_lib_api constexpr bool operator>(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return (left <=> right) > 0;
}

template <class T1, class T2>
    requires __pair_compare::__less<T1> && __pair_compare::__less<T2>
asc_stl_lib_api constexpr bool operator<=(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return (left <=> right) <= 0;
}

template <class T1, class T2>
    requires __pair_compare::__less<T1> && __pair_compare::__less<T2>
asc_stl_lib_api constexpr bool operator>=(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return (left <=> right) >= 0;
}
#else
template <class T1, class T2>
asc_stl_lib_api constexpr bool operator<(const pair<T1, T2>& left, const pair<T1, T2>& right) noexcept(
    noexcept(left.first < right.first && left.second < right.second))
{
    return left.first < right.first || (!(right.first < left.first) && left.second < right.second);
}

template <class T1, class T2>
asc_stl_lib_api constexpr bool operator>(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return right < left;
}

template <class T1, class T2>
asc_stl_lib_api constexpr bool operator<=(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return !(right < left);
}

template <class T1, class T2>
asc_stl_lib_api constexpr bool operator>=(const pair<T1, T2>& left, const pair<T1, T2>& right)
{
    return !(left < right);
}
#endif

template <class T1, class T2>
struct tuple_size<pair<T1, T2>> : integral_constant<size_t, 2> {};
template <class T1, class T2>
struct tuple_element<0, pair<T1, T2>> {
    using type = T1;
};
template <class T1, class T2>
struct tuple_element<1, pair<T1, T2>> {
    using type = T2;
};

template <size_t Index, class T1, class T2>
asc_stl_lib_api constexpr tuple_element_t<Index, pair<T1, T2>>& get(pair<T1, T2>& value) noexcept
{
    if constexpr (Index == 0) {
        return value.first;
    } else {
        static_assert(Index == 1, "pair get index out of range");
        return value.second;
    }
}
template <size_t Index, class T1, class T2>
asc_stl_lib_api constexpr const tuple_element_t<Index, pair<T1, T2>>& get(const pair<T1, T2>& value) noexcept
{
    if constexpr (Index == 0) {
        return value.first;
    } else {
        static_assert(Index == 1, "pair get index out of range");
        return value.second;
    }
}
template <size_t Index, class T1, class T2>
asc_stl_lib_api constexpr tuple_element_t<Index, pair<T1, T2>>&& get(pair<T1, T2>&& value) noexcept
{
    return ::asc::std::forward<tuple_element_t<Index, pair<T1, T2>>>(::asc::std::get<Index>(value));
}
template <size_t Index, class T1, class T2>
asc_stl_lib_api constexpr const tuple_element_t<Index, pair<T1, T2>>&& get(const pair<T1, T2>&& value) noexcept
{
    return ::asc::std::forward<const tuple_element_t<Index, pair<T1, T2>>>(::asc::std::get<Index>(value));
}

template <class T, class U>
asc_stl_lib_api constexpr T& get(pair<T, U>& value) noexcept
{
    return value.first;
}
template <class T, class U>
asc_stl_lib_api constexpr const T& get(const pair<T, U>& value) noexcept
{
    return value.first;
}
template <class T, class U>
asc_stl_lib_api constexpr T&& get(pair<T, U>&& value) noexcept
{
    return ::asc::std::forward<T>(value.first);
}
template <class T, class U>
asc_stl_lib_api constexpr const T&& get(const pair<T, U>&& value) noexcept
{
    return ::asc::std::forward<const T>(value.first);
}
template <class T, class U>
asc_stl_lib_api constexpr T& get(pair<U, T>& value) noexcept
{
    return value.second;
}
template <class T, class U>
asc_stl_lib_api constexpr const T& get(const pair<U, T>& value) noexcept
{
    return value.second;
}
template <class T, class U>
asc_stl_lib_api constexpr T&& get(pair<U, T>&& value) noexcept
{
    return ::asc::std::forward<T>(value.second);  // NOLINT(build/include_what_you_use)
}
template <class T, class U>
asc_stl_lib_api constexpr const T&& get(const pair<U, T>&& value) noexcept
{
    return ::asc::std::forward<const T>(value.second);  // NOLINT(build/include_what_you_use)
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_utility_pair_h
