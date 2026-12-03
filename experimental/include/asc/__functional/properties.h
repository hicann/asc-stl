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

#ifndef asc_stl_lib_experimental_functional_properties_h
#define asc_stl_lib_experimental_functional_properties_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "operations.h"
#include <asc/std/__type_traits/is_integer.h>
#include <asc/std/functional>
#include <asc/std/limits>

namespace asc {
namespace detail {

template <class F, class T, template <class> class Operation>
inline constexpr bool matches = asc::std::is_same_v<F, Operation<T>> || asc::std::is_same_v<F, Operation<void>>;

template <class T>
inline constexpr bool functional_integer_operand_v = asc::std::__is_integer_v<T>
#if CANN_ASC_STL_DETAIL_HAS_INT128()
    && !asc::std::is_same_v<T, __int128_t> && !asc::std::is_same_v<T, __uint128_t>
#endif
    ;

template <class T>
inline constexpr bool functional_extrema_operand_v =
    functional_integer_operand_v<T> || asc::std::is_same_v<T, bool> || asc::std::is_same_v<T, char> ||
    asc::std::is_same_v<T, wchar_t> || asc::std::is_same_v<T, char16_t> || asc::std::is_same_v<T, char32_t>
#if CANN_ASC_STL_DETAIL_HAS_CHAR8_T()
    || asc::std::is_same_v<T, char8_t>
#endif
    ;

template <class F, class T, bool = functional_extrema_operand_v<T>>
struct operation_properties {
    static constexpr bool is_commutative = false;
    static constexpr bool is_associative = false;
    static constexpr bool has_identity_element = false;
    static constexpr bool has_absorbing_element = false;
};

template <class F, class T>
struct operation_properties<F, T, true> {
    static constexpr bool boolean = asc::std::is_same_v<T, bool>;
    static constexpr bool arithmetic = functional_integer_operand_v<T>;
    static constexpr bool unsigned_number = arithmetic && asc::std::is_unsigned_v<T>;
    static constexpr bool add = arithmetic && matches<F, T, asc::std::plus>;
    static constexpr bool multiply = arithmetic && matches<F, T, asc::std::multiplies>;
    static constexpr bool band = unsigned_number && matches<F, T, asc::std::bit_and>;
    static constexpr bool bor = unsigned_number && matches<F, T, asc::std::bit_or>;
    static constexpr bool bxor = unsigned_number && matches<F, T, asc::std::bit_xor>;
    static constexpr bool land = boolean && matches<F, T, asc::std::logical_and>;
    static constexpr bool lor = boolean && matches<F, T, asc::std::logical_or>;
    static constexpr bool max = matches<F, T, maximum>;
    static constexpr bool min = matches<F, T, minimum>;
    static constexpr T upper = (asc::std::numeric_limits<T>::max)();
    static constexpr T lower = (asc::std::numeric_limits<T>::lowest)();

    using Promoted = decltype(+T{});
    static constexpr unsigned long long promoted_max = (asc::std::numeric_limits<Promoted>::max)();
    static constexpr unsigned long long unsigned_max = static_cast<unsigned long long>(upper);
    static constexpr bool full_add =
        unsigned_number && (asc::std::is_unsigned_v<Promoted> || unsigned_max <= promoted_max / 2);
    static constexpr bool full_multiply =
        unsigned_number && (asc::std::is_unsigned_v<Promoted> || unsigned_max <= promoted_max / unsigned_max);

    static constexpr bool is_commutative =
        (add && full_add) || (multiply && full_multiply) || band || bor || bxor || land || lor || max || min;
    static constexpr bool is_associative =
        (add && full_add) || (multiply && full_multiply) || band || bor || bxor || land || lor || max || min;
    static constexpr bool has_identity_element = add || multiply || band || bor || bxor || land || lor || max || min;
    static constexpr bool has_absorbing_element = multiply || band || bor || land || lor || max || min;

    CANN_ASC_STL_HOST_DEVICE static constexpr T identity() noexcept
    {
        if constexpr (min || band) {
            return upper;
        } else if constexpr (max) {
            return lower;
        } else {
            return static_cast<T>(multiply || land);
        }
    }

    CANN_ASC_STL_HOST_DEVICE static constexpr T absorber() noexcept
    {
        if constexpr (max || bor || lor) {
            return upper;
        } else if constexpr (min) {
            return lower;
        } else {
            return T{};
        }
    }
};

}  // namespace detail

template <class F, class T>
inline constexpr bool has_absorbing_element_v = detail::operation_properties<F, T>::has_absorbing_element;
template <class F, class T>
inline constexpr bool has_identity_element_v = detail::operation_properties<F, T>::has_identity_element;
template <class F, class T>
inline constexpr bool is_associative_v = detail::operation_properties<F, T>::is_associative;
template <class F, class T>
inline constexpr bool is_commutative_v = detail::operation_properties<F, T>::is_commutative;

template <class F, class T, asc::std::enable_if_t<has_identity_element_v<F, T>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr T identity_element() noexcept
{
    return detail::operation_properties<F, T>::identity();
}

template <class F, class T, asc::std::enable_if_t<has_absorbing_element_v<F, T>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr T absorbing_element() noexcept
{
    return detail::operation_properties<F, T>::absorber();
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_functional_properties_h
