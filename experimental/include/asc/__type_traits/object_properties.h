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

#ifndef asc_stl_lib_experimental_type_traits_object_properties_h
#define asc_stl_lib_experimental_type_traits_object_properties_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_gcc)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_clang)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_msvc)
#pragma system_header
#endif

#include "type_properties.h"
#include "vector_size.h"
#include <asc/std/__fwd/array.h>
#include <asc/std/__fwd/complex.h>
#include <asc/std/__utility/integer_sequence.h>
#include <asc/std/__utility/pair.h>
#include <asc/std/tuple>
#include <asc/std/type_traits>

namespace asc {

namespace detail {

// Aggregate initialization probes member types without constructing an object.
struct aggregate_argument {
    template <class Member>
    operator Member&&() const;
};

struct aggregate_value_argument {
    template <class Member>
    operator Member() const;
};

struct blocked_aggregate_argument {};

template <template <class> class Predicate>
struct checked_aggregate_argument {
    template <class Member, asc::std::enable_if_t<Predicate<asc::std::remove_cvref_t<Member>>::value, int> = 0>
    operator Member&&() const;
};

template <class T, class Argument, asc::std::size_t... I>
auto aggregate_initializer(asc::std::index_sequence<I...>) -> decltype(T{(static_cast<void>(I), Argument{})...});

template <class T, class Argument, asc::std::size_t N, class = void>
inline constexpr bool accepts_aggregate_initializer = false;
template <class T, class Argument, asc::std::size_t N>
inline constexpr bool accepts_aggregate_initializer<T, Argument, N,
    asc::std::void_t<decltype(aggregate_initializer<T, Argument>(asc::std::make_index_sequence<N>{}))>> = true;

inline constexpr asc::std::size_t max_aggregate_members = 8;

template <class T, class Argument, asc::std::size_t N = 1>
constexpr asc::std::size_t aggregate_arity() noexcept
{
    if constexpr (!accepts_aggregate_initializer<T, Argument, N>) {
        return N - 1;
    } else if constexpr (N > max_aggregate_members) {
        return N;
    } else {
        return aggregate_arity<T, Argument, N + 1>();
    }
}

// Check that each initializer needs a conversion to its member type.
template <class T, asc::std::size_t Position, asc::std::size_t... I>
auto accepts_blocked_argument(asc::std::index_sequence<I...>,
    int) -> decltype(T{asc::std::conditional_t<I == Position, blocked_aggregate_argument, aggregate_argument>{}...},
             asc::std::true_type{});

template <class T, asc::std::size_t Position>
auto accepts_blocked_argument(...) -> asc::std::false_type;

template <class T, asc::std::size_t... I>
constexpr bool aggregate_members_are_detectable(asc::std::index_sequence<I...> indices) noexcept
{
    return (!decltype(accepts_blocked_argument<T, I>(indices, 0))::value && ...);
}

template <class T, template <class> class Predicate>
constexpr bool aggregate_members_satisfy() noexcept
{
    if constexpr (!asc::std::is_aggregate_v<T> || asc::std::is_union_v<T>) {
        return false;
    } else if constexpr (asc::std::is_empty_v<T>) {
        return true;
    } else {
        constexpr auto arity = aggregate_arity<T, aggregate_argument>();
        // A prvalue also exposes immovable members that can be omitted by the rvalue probe.
        if constexpr (arity == 0 || arity > max_aggregate_members ||
            arity != aggregate_arity<T, aggregate_value_argument>()) {
            return false;
        } else {
            return accepts_aggregate_initializer<T, checked_aggregate_argument<Predicate>, arity> &&
                aggregate_members_are_detectable<T>(asc::std::make_index_sequence<arity>{});
        }
    }
}

template <class T>
struct bitwise_properties;
template <class T>
using bitwise_default = bitwise_properties<asc::std::remove_cv_t<T>>;

template <class T>
constexpr bool bitwise_comparable() noexcept
{
    if constexpr (floating_point<T> || is_extended_fp_vector_type_v<T> || asc::std::is_union_v<T>) {
        return false;
    } else if constexpr (!asc::std::has_unique_object_representations_v<T>) {
        return false;
    } else if constexpr (asc::std::is_aggregate_v<T>) {
        return aggregate_members_satisfy<T, bitwise_default>();
    } else {
        return true;
    }
}

template <class T>
struct bitwise_properties : asc::std::bool_constant<bitwise_comparable<T>()> {};

template <class T>
struct bitwise_properties<T[]> : bitwise_default<T> {};
template <class T, asc::std::size_t N>
struct bitwise_properties<T[N]> : bitwise_default<T> {};
template <class T, asc::std::size_t N>
struct bitwise_properties<asc::std::array<T, N>> : bitwise_default<T> {};

template <class First, class Second>
struct bitwise_properties<asc::std::pair<First, Second>>
    : asc::std::bool_constant<sizeof(asc::std::pair<First, Second>) == sizeof(First) + sizeof(Second) &&
          bitwise_default<First>::value && bitwise_default<Second>::value> {};

template <class... Ts>
struct bitwise_properties<asc::std::tuple<Ts...>>
    : asc::std::bool_constant<(sizeof...(Ts) == 0 || sizeof(asc::std::tuple<Ts...>) == (sizeof(Ts) + ... + 0)) &&
          (bitwise_default<Ts>::value && ...)> {};

template <class T>
struct bitwise_properties<asc::std::complex<T>> : asc::std::false_type {};

}  // namespace detail

template <class T>
inline constexpr bool is_bitwise_comparable_v = detail::bitwise_properties<T>::value;
template <class T>
inline constexpr bool is_bitwise_comparable_v<const T> = is_bitwise_comparable_v<T>;
template <class T>
inline constexpr bool is_bitwise_comparable_v<volatile T> = is_bitwise_comparable_v<T>;
template <class T>
inline constexpr bool is_bitwise_comparable_v<const volatile T> = is_bitwise_comparable_v<T>;
template <class T>
using is_bitwise_comparable = asc::std::bool_constant<is_bitwise_comparable_v<T>>;

}  // namespace asc

#endif  // asc_stl_lib_experimental_type_traits_object_properties_h
