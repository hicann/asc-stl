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

#ifndef asc_stl_lib_experimental_numeric_types_bits_h
#define asc_stl_lib_experimental_numeric_types_bits_h

#include <asc/__detail/precondition.h>
#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "traits.h"

namespace asc {
template <class T>
CANN_ASC_STL_HOST_DEVICE constexpr T from_bits(typename numeric_format_traits<T>::storage_type bits) noexcept
{
    if constexpr (numeric_format_traits<T>::bits == 4 && numeric_format_traits<T>::lanes == 1) {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(!(bits > 15), "invalid packed element or index");
        if (bits > 15)
            __builtin_unreachable();
    }
    return detail::encoding_access::make<T>(bits);
}

template <class T>
CANN_ASC_STL_HOST_DEVICE constexpr auto to_bits(T value) noexcept -> typename numeric_format_traits<T>::storage_type
{
    return detail::encoding_access::get(value);
}

template <class Packed, asc::std::enable_if_t<detail::packed_format<Packed>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr Packed pack_elements(asc::std::uint8_t low, asc::std::uint8_t high) noexcept
{
    CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(!(low > 15 || high > 15), "invalid packed element or index");
    if (low > 15 || high > 15)
        __builtin_unreachable();
    return from_bits<Packed>(static_cast<asc::std::uint8_t>((high << 4) | low));
}

template <class Packed, asc::std::enable_if_t<detail::packed_format<Packed>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr asc::std::uint8_t unpack_element(Packed value, unsigned index) noexcept
{
    CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(!(index > 1), "invalid packed element or index");
    if (index > 1)
        __builtin_unreachable();
    return static_cast<asc::std::uint8_t>((to_bits(value) >> (4 * index)) & 15);
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_types_bits_h
