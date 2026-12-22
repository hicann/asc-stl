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

#ifndef asc_stl_lib_guard_detail_numeric_types_bits_h
#define asc_stl_lib_guard_detail_numeric_types_bits_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/precondition.h>
#include <asc/__numeric_types/traits.h>
#include <asc/std/__exception/terminate.h>
#include <asc/std/__type_traits/enable_if.h>

namespace asc {
namespace detail {

// The installed packing API guarantees termination even without assertions.
#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
__aicore__ inline void terminate_invalid_packed_element() noexcept
{
    shared_precondition_failed();
}

__host__ inline void terminate_invalid_packed_element() noexcept
#else
CANN_ASC_STL_DETAIL_NUMERIC_API void terminate_invalid_packed_element() noexcept
#endif
{
    ::asc::std::terminate();
}

}  // namespace detail

template <class T>
CANN_ASC_STL_DETAIL_NUMERIC_API constexpr typename numeric_format_traits<T>::storage_type to_bits(T value) noexcept
{
    return detail::numeric_access::read(value);
}

template <class T>
CANN_ASC_STL_DETAIL_NUMERIC_API constexpr T from_bits(typename numeric_format_traits<T>::storage_type bits) noexcept
{
    if constexpr (numeric_format_traits<T>::format == numeric_format::int4) {
        if (bits > 15) {
            detail::terminate_invalid_packed_element();
        }
    }
    return detail::numeric_access::make<numeric_format_traits<T>::format>(bits);
}

template <class Packed, asc::std::enable_if_t<(numeric_format_traits<Packed>::lanes == 2), int> = 0>
CANN_ASC_STL_DETAIL_NUMERIC_API constexpr Packed pack_elements(asc::std::uint8_t low, asc::std::uint8_t high) noexcept
{
    if (low > 15 || high > 15) {
        detail::terminate_invalid_packed_element();
    }
    return asc::from_bits<Packed>(static_cast<asc::std::uint8_t>(low | (high << 4)));
}

template <class Packed, asc::std::enable_if_t<(numeric_format_traits<Packed>::lanes == 2), int> = 0>
CANN_ASC_STL_DETAIL_NUMERIC_API constexpr asc::std::uint8_t unpack_element(Packed value, unsigned index) noexcept
{
    if (index > 1) {
        detail::terminate_invalid_packed_element();
    }
    return static_cast<asc::std::uint8_t>((asc::to_bits(value) >> (index * 4)) & 15);
}

}  // namespace asc

#endif  // asc_stl_lib_guard_detail_numeric_types_bits_h
