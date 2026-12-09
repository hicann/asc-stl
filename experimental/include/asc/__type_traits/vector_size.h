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

#ifndef CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_SIZE_H
#define CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_SIZE_H

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/std/cstdint>
#include <asc/std/type_traits>

namespace asc {

namespace detail {

template <class T>
struct vector_scalar {
    using type = T;
};
template <>
struct vector_scalar<void> {};

template <class Scalar, asc::std::size_t Size, bool ExtendedFloat = false>
struct native_vector_description {
    using scalar = vector_scalar<Scalar>;
    static constexpr asc::std::size_t size = Size;
    static constexpr bool extended_float = ExtendedFloat;
};

// Each entry supplies the component count, scalar type, and floating-point classification.
template <class V>
struct native_vector_info : native_vector_description<void, 0> {};

#if (CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && !defined(__NPU_ARCH__)) || \
    (CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510)
// Public SIMT short vectors.
template <>
struct native_vector_info<::char2> : native_vector_description<asc::std::int8_t, 2> {};
template <>
struct native_vector_info<::char4> : native_vector_description<asc::std::int8_t, 4> {};

template <>
struct native_vector_info<::uchar2> : native_vector_description<asc::std::uint8_t, 2> {};
template <>
struct native_vector_info<::uchar4> : native_vector_description<asc::std::uint8_t, 4> {};

template <>
struct native_vector_info<::short2> : native_vector_description<asc::std::int16_t, 2> {};
template <>
struct native_vector_info<::short4> : native_vector_description<asc::std::int16_t, 4> {};

template <>
struct native_vector_info<::ushort2> : native_vector_description<asc::std::uint16_t, 2> {};
template <>
struct native_vector_info<::ushort4> : native_vector_description<asc::std::uint16_t, 4> {};

template <>
struct native_vector_info<::int2> : native_vector_description<asc::std::int32_t, 2> {};
template <>
struct native_vector_info<::int4> : native_vector_description<asc::std::int32_t, 4> {};

template <>
struct native_vector_info<::uint2> : native_vector_description<asc::std::uint32_t, 2> {};
template <>
struct native_vector_info<::uint4> : native_vector_description<asc::std::uint32_t, 4> {};

template <>
struct native_vector_info<::long2> : native_vector_description<long, 2> {};
template <>
struct native_vector_info<::long4> : native_vector_description<long, 4> {};

template <>
struct native_vector_info<::ulong2> : native_vector_description<unsigned long, 2> {};
template <>
struct native_vector_info<::ulong4> : native_vector_description<unsigned long, 4> {};

template <>
struct native_vector_info<::longlong2> : native_vector_description<long long, 2> {};
template <>
struct native_vector_info<::longlong4> : native_vector_description<long long, 4> {};

template <>
struct native_vector_info<::ulonglong2> : native_vector_description<unsigned long long, 2> {};
template <>
struct native_vector_info<::ulonglong4> : native_vector_description<unsigned long long, 4> {};

template <>
struct native_vector_info<::float2> : native_vector_description<float, 2> {};
template <>
struct native_vector_info<::float4> : native_vector_description<float, 4> {};

template <>
struct native_vector_info<::half2> : native_vector_description<::half, 2, true> {};
template <>
struct native_vector_info<::dim3> : native_vector_description<unsigned int, 3> {};
#endif

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
// Public low-precision SIMT short vectors.
template <>
struct native_vector_info<::bfloat16x2_t> : native_vector_description<::bfloat16_t, 2, true> {};
template <>
struct native_vector_info<::hifloat8x2_t> : native_vector_description<::hifloat8_t, 2, true> {};
template <>
struct native_vector_info<::float8_e4m3x2_t> : native_vector_description<::float8_e4m3_t, 2, true> {};
template <>
struct native_vector_info<::float8_e5m2x2_t> : native_vector_description<::float8_e5m2_t, 2, true> {};
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
// A public dav-3510 SIMD data register holds 256 bytes.
// Mask registers have no dedicated entry. A mask alias of a short vector uses its entry.
// Also exposed as vector_int8_t.
template <>
struct native_vector_info<::vector_s8> : native_vector_description<char, 256> {};
// Also exposed as vector_uint8_t.
template <>
struct native_vector_info<::vector_u8> : native_vector_description<unsigned char, 256> {};
// Also exposed as vector_int16_t.
template <>
struct native_vector_info<::vector_s16> : native_vector_description<short, 128> {};
// Also exposed as vector_uint16_t.
template <>
struct native_vector_info<::vector_u16> : native_vector_description<unsigned short, 128> {};
// Also exposed as vector_int32_t.
template <>
struct native_vector_info<::vector_s32> : native_vector_description<int, 64> {};
// Also exposed as vector_uint32_t.
template <>
struct native_vector_info<::vector_u32> : native_vector_description<unsigned int, 64> {};
// Also exposed as vector_int64_t.
template <>
struct native_vector_info<::vector_s64> : native_vector_description<long long, 32> {};
// Also exposed as vector_uint64_t.
template <>
struct native_vector_info<::vector_u64> : native_vector_description<unsigned long long, 32> {};
// Also exposed as vector_float.
template <>
struct native_vector_info<::vector_f32> : native_vector_description<float, 64> {};
// Also exposed as vector_half.
template <>
struct native_vector_info<::vector_f16> : native_vector_description<::half, 128, true> {};
// Also exposed as vector_bfloat16_t.
template <>
struct native_vector_info<::vector_bf16> : native_vector_description<::bfloat16_t, 128, true> {};
// Also exposed as vector_hifloat8_t.
template <>
struct native_vector_info<::vector_hif8> : native_vector_description<::hifloat8_t, 256, true> {};
// Also exposed as vector_fp8_e4m3fn_t.
template <>
struct native_vector_info<::vector_f8e4m3> : native_vector_description<::float8_e4m3_t, 256, true> {};
// Also exposed as vector_fp8_e5m2_t.
template <>
struct native_vector_info<::vector_f8e5m2> : native_vector_description<::float8_e5m2_t, 256, true> {};
// Also exposed as vector_fp8_e8m0_t.
template <>
struct native_vector_info<::vector_f8e8m0> : native_vector_description<::float8_e8m0_t, 256, true> {};

// Packed registers hold two four-bit components per byte.
// The compiler provides no native type for a single four-bit component.
// Also exposed as vector_int4x2_t.
template <>
struct native_vector_info<::vector_s4x2> : native_vector_description<void, 512> {};
// Also exposed as vector_fp4x2_e1m2_t.
template <>
struct native_vector_info<::vector_f4e1m2x2> : native_vector_description<void, 512, true> {};
// Also exposed as vector_fp4x2_e2m1_t.
template <>
struct native_vector_info<::vector_f4e2m1x2> : native_vector_description<void, 512, true> {};
#endif

template <class V>
using vector_info = native_vector_info<asc::std::remove_cv_t<V>>;

}  // namespace detail

template <class V>
inline constexpr asc::std::size_t vector_size_v = detail::vector_info<V>::size;
template <class V>
using vector_size = asc::std::integral_constant<asc::std::size_t, vector_size_v<V>>;

template <class V>
inline constexpr bool is_vector_type_v = vector_size_v<V> != 0;
template <class V>
using is_vector_type = asc::std::bool_constant<is_vector_type_v<V>>;

template <class V>
inline constexpr bool is_extended_fp_vector_type_v = detail::vector_info<V>::extended_float;
template <class V>
using is_extended_fp_vector_type = asc::std::bool_constant<is_extended_fp_vector_type_v<V>>;

template <class V>
struct scalar_type : detail::vector_info<V>::scalar {};
template <class V>
using scalar_type_t = typename scalar_type<V>::type;

}  // namespace asc

#endif  // CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_SIZE_H
