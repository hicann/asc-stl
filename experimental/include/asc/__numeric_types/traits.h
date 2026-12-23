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

#ifndef asc_stl_lib_experimental_numeric_types_traits_h
#define asc_stl_lib_experimental_numeric_types_traits_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "storage.h"
#include "native_representation.h"
#include <asc/std/type_traits>

namespace asc {
namespace detail {

template <class T>
struct format_info {};

template <class Storage, numeric_format Format, unsigned Bits, unsigned Lanes>
struct format_layout {
    using storage_type = Storage;
    static constexpr numeric_format format = Format;
    static constexpr unsigned bits = Bits;
    static constexpr unsigned lanes = Lanes;
    static constexpr unsigned storage_bits = 8 * sizeof(Storage);
};

template <>
struct format_info<float16> : format_layout<asc::std::uint16_t, numeric_format::fp16, 16, 1> {};

template <>
struct format_info<bfloat16> : format_layout<asc::std::uint16_t, numeric_format::bf16, 16, 1> {};

template <>
struct format_info<float8_e4m3fn> : format_layout<asc::std::uint8_t, numeric_format::fp8_e4m3fn, 8, 1> {};

template <>
struct format_info<float8_e5m2> : format_layout<asc::std::uint8_t, numeric_format::fp8_e5m2, 8, 1> {};

template <>
struct format_info<float8_e8m0> : format_layout<asc::std::uint8_t, numeric_format::fp8_e8m0, 8, 1> {};

template <>
struct format_info<hifloat8> : format_layout<asc::std::uint8_t, numeric_format::hif8, 8, 1> {};

template <>
struct format_info<float4_e2m1> : format_layout<asc::std::uint8_t, numeric_format::fp4_e2m1, 4, 1> {};

template <>
struct format_info<float4_e2m1x2> : format_layout<asc::std::uint8_t, numeric_format::fp4_e2m1x2, 4, 2> {};

template <>
struct format_info<float4_e1m2> : format_layout<asc::std::uint8_t, numeric_format::fp4_e1m2, 4, 1> {};

template <>
struct format_info<float4_e1m2x2> : format_layout<asc::std::uint8_t, numeric_format::fp4_e1m2x2, 4, 2> {};

template <>
struct format_info<int4x2> : format_layout<asc::std::uint8_t, numeric_format::int4x2, 4, 2> {};

template <>
struct format_info<int4> : format_layout<asc::std::uint8_t, numeric_format::int4, 4, 1> {};

template <class T>
inline constexpr bool packed_format =
    asc::std::is_same_v<T, float4_e1m2x2> || asc::std::is_same_v<T, float4_e2m1x2> || asc::std::is_same_v<T, int4x2>;

}  // namespace detail

template <class T>
struct numeric_format_traits : detail::format_info<T>, detail::native_format<T> {};

template <class T>
using native_numeric_t = typename numeric_format_traits<T>::native_type;

}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_types_traits_h
