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

#ifndef asc_stl_lib_experimental_numeric_types_conversion_h
#define asc_stl_lib_experimental_numeric_types_conversion_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "bits.h"
#include "native.h"
#include "float_encoding.h"

#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    !defined(__FAST_MATH__) && __has_include(<simt_api/asc_fp16.h>) && __has_include(<simt_api/asc_bf16.h>)
#include <simt_api/asc_fp16.h>
#include <simt_api/asc_bf16.h>
#define asc_stl_lib_numeric_simt_conversions 1
#else
#define asc_stl_lib_numeric_simt_conversions 0
#endif

namespace asc {
namespace detail {

template <class T>
inline constexpr bool wide_format = asc::std::is_same_v<T, float16> || asc::std::is_same_v<T, bfloat16>;

template <class T>
inline constexpr bool small_format = asc::std::is_same_v<T, float8_e4m3fn> || asc::std::is_same_v<T, float8_e5m2> ||
    asc::std::is_same_v<T, float8_e8m0> || asc::std::is_same_v<T, hifloat8> || asc::std::is_same_v<T, float4_e2m1> ||
    asc::std::is_same_v<T, float4_e1m2>;

template <class T>
inline constexpr bool low_precision_float = wide_format<T> || small_format<T>;

template <class T, rounding_mode R, saturation_mode S>
inline constexpr bool can_narrow = (wide_format<T> && static_cast<unsigned>(R) <= 3 && S == saturation_mode::none) ||
    (small_format<T> && (S == saturation_mode::none || S == saturation_mode::finite) &&
        (R == rounding_mode::nearest_even ||
            (asc::std::is_same_v<T, float8_e8m0> &&
                (R == rounding_mode::toward_zero || R == rounding_mode::toward_positive))));

#if asc_stl_lib_numeric_simt_conversions
// Forward the rounding direction. Floating-point saturation is not advertised.
template <class To, rounding_mode R>
CANN_ASC_STL_SIMT_API To narrow_simt_float(float value) noexcept
{
    if constexpr (asc::std::is_same_v<To, float16>) {
        if constexpr (R == rounding_mode::nearest_even) {
            return from_native_numeric<To>(::__float2half_rn(value));
        } else if constexpr (R == rounding_mode::toward_zero) {
            return from_native_numeric<To>(::__float2half_rz(value));
        } else if constexpr (R == rounding_mode::toward_positive) {
            return from_native_numeric<To>(::__float2half_ru(value));
        } else {
            return from_native_numeric<To>(::__float2half_rd(value));
        }
    } else {
        if constexpr (R == rounding_mode::nearest_even) {
            return from_native_numeric<To>(::__float2bfloat16_rn(value));
        } else if constexpr (R == rounding_mode::toward_zero) {
            return from_native_numeric<To>(::__float2bfloat16_rz(value));
        } else if constexpr (R == rounding_mode::toward_positive) {
            return from_native_numeric<To>(::__float2bfloat16_ru(value));
        } else {
            return from_native_numeric<To>(::__float2bfloat16_rd(value));
        }
    }
}
#endif

}  // namespace detail

template <class To, class From, rounding_mode R = rounding_mode::nearest_even,
    saturation_mode S = saturation_mode::none>
inline constexpr bool is_numeric_conversion_supported_v =
#if defined(__FAST_MATH__) || \
    (CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ != 3510)
    false;
#else
    ((asc::std::is_same_v<From, float> || detail::low_precision_float<From>) && detail::can_narrow<To, R, S>) ||
    (asc::std::is_same_v<To, float> && detail::low_precision_float<From> && R == rounding_mode::nearest_even &&
        S == saturation_mode::none) ||
    (asc::std::is_same_v<From, asc::std::int32_t> && asc::std::is_same_v<To, int4> &&
        R == rounding_mode::nearest_even && S == saturation_mode::finite) ||
    (asc::std::is_same_v<From, int4> && asc::std::is_same_v<To, asc::std::int32_t> &&
        R == rounding_mode::nearest_even && S == saturation_mode::none);
#endif

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none,
    class From, asc::std::enable_if_t<is_numeric_conversion_supported_v<To, From, R, S>, int> = 0>
CANN_ASC_STL_HOST_DEVICE To numeric_convert(From value) noexcept
{
    if constexpr (asc::std::is_same_v<To, int4>) {
        const auto clamped = value < -8 ? -8 : (value > 7 ? 7 : value);
        return from_bits<int4>(static_cast<asc::std::uint8_t>(clamped) & 15);
    } else if constexpr (asc::std::is_same_v<From, int4>) {
        const int bits = to_bits(value);
        return bits < 8 ? bits : bits - 16;
    } else if constexpr (asc::std::is_same_v<To, From>) {
        return value;
    } else if constexpr (asc::std::is_same_v<From, float>) {
#if asc_stl_lib_numeric_simt_conversions
        if constexpr (detail::wide_format<To>)
            return detail::narrow_simt_float<To, R>(value);
#endif
        return detail::narrow_float<To, R, S>(value);
    } else if constexpr (asc::std::is_same_v<To, float>) {
#if asc_stl_lib_numeric_simt_conversions
        if constexpr (asc::std::is_same_v<From, float16>)
            return ::__half2float(to_native_numeric(value));
        if constexpr (asc::std::is_same_v<From, bfloat16>)
            return ::__bfloat162float(to_native_numeric(value));
#endif
        return detail::widen_float(value);
    } else {
        // Every supported input has an exact finite representation in float.
        return numeric_convert<To, R, S>(numeric_convert<float>(value));
    }
}

}  // namespace asc

#undef asc_stl_lib_numeric_simt_conversions
#endif  // asc_stl_lib_experimental_numeric_types_conversion_h
