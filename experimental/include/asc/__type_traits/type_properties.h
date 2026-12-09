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

#ifndef asc_stl_lib_experimental_type_traits_type_properties_h
#define asc_stl_lib_experimental_type_traits_type_properties_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/numeric_types>
#include <asc/std/type_traits>

namespace asc {

namespace detail {

template <class T, class = void>
struct encoding_properties {
    static constexpr bool registered = false;
    static constexpr bool extended_float = false;
    static constexpr bool packed = false;
};

template <class T>
struct encoding_properties<T, asc::std::void_t<typename numeric_format_traits<T>::storage_type>> {
    using traits = numeric_format_traits<T>;
    static constexpr bool registered = true;
    static constexpr bool extended_float = traits::format == numeric_format::fp16 ||
        traits::format == numeric_format::bf16 || traits::format == numeric_format::fp8_e4m3fn ||
        traits::format == numeric_format::fp8_e5m2 || traits::format == numeric_format::hif8;
    static constexpr bool packed = traits::lanes > 1;
};

template <class T>
inline constexpr bool native_low_precision = false;

template <class T>
inline constexpr bool native_extended_float = false;

template <class T>
inline constexpr bool native_packed = false;

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
template <>
inline constexpr bool native_low_precision<::half> = true;
template <>
inline constexpr bool native_extended_float<::half> = true;
template <>
inline constexpr bool native_low_precision<::bfloat16_t> = true;
template <>
inline constexpr bool native_extended_float<::bfloat16_t> = true;
template <>
inline constexpr bool native_low_precision<::float8_e4m3_t> = true;
template <>
inline constexpr bool native_extended_float<::float8_e4m3_t> = true;
template <>
inline constexpr bool native_low_precision<::float8_e5m2_t> = true;
template <>
inline constexpr bool native_extended_float<::float8_e5m2_t> = true;
template <>
inline constexpr bool native_low_precision<::hifloat8_t> = true;
template <>
inline constexpr bool native_extended_float<::hifloat8_t> = true;

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
// These types are exposed by the SIMD C API.
template <>
inline constexpr bool native_low_precision<::float8_e8m0_t> = true;
template <>
inline constexpr bool native_low_precision<::float4_e1m2x2_t> = true;
template <>
inline constexpr bool native_packed<::float4_e1m2x2_t> = true;
template <>
inline constexpr bool native_low_precision<::float4_e2m1x2_t> = true;
template <>
inline constexpr bool native_packed<::float4_e2m1x2_t> = true;
template <>
inline constexpr bool native_low_precision<::int4x2_t> = true;
template <>
inline constexpr bool native_packed<::int4x2_t> = true;
#endif
#endif

template <class T>
inline constexpr bool additional_floating_point = false;

#if CANN_ASC_STL_DETAIL_HAS_FLOAT128()
template <>
inline constexpr bool additional_floating_point<__float128> = true;
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && !defined(__NPU_ARCH__)
template <>
inline constexpr bool additional_floating_point<::half> = true;
#elif CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
template <>
inline constexpr bool additional_floating_point<::float8_e8m0_t> = true;
#endif

template <class T>
inline constexpr bool extended_float = encoding_properties<T>::extended_float || native_extended_float<T>;

template <class T>
inline constexpr bool floating_point = asc::std::is_floating_point_v<T> || extended_float<asc::std::remove_cv_t<T>> ||
    asc::std::is_same_v<asc::std::remove_cv_t<T>, float8_e8m0> || additional_floating_point<asc::std::remove_cv_t<T>>;

}  // namespace detail

template <class T>
inline constexpr bool is_floating_point_v = detail::floating_point<T>;
template <class T>
using is_floating_point = asc::std::bool_constant<is_floating_point_v<T>>;

template <class T>
struct is_extended_floating_point : asc::std::bool_constant<detail::extended_float<asc::std::remove_cv_t<T>>> {};
template <class T>
inline constexpr bool is_extended_floating_point_v = is_extended_floating_point<T>::value;

template <class T>
struct is_low_precision : asc::std::bool_constant<detail::encoding_properties<asc::std::remove_cv_t<T>>::registered ||
                              detail::native_low_precision<asc::std::remove_cv_t<T>>> {};
template <class T>
inline constexpr bool is_low_precision_v = is_low_precision<T>::value;

template <class T>
struct is_packed_numeric : asc::std::bool_constant<detail::encoding_properties<asc::std::remove_cv_t<T>>::packed ||
                               detail::native_packed<asc::std::remove_cv_t<T>>> {};
template <class T>
inline constexpr bool is_packed_numeric_v = is_packed_numeric<T>::value;

}  // namespace asc

#endif  // asc_stl_lib_experimental_type_traits_type_properties_h
