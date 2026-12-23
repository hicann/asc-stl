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

#ifndef asc_stl_lib_experimental_numeric_types_vector_float_h
#define asc_stl_lib_experimental_numeric_types_vector_float_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    !defined(__FAST_MATH__) && __has_include(<c_api/reg_compute/reg_convert.h>)
#include <asc/std/type_traits>
#include <c_api/asc_simd.h>

namespace asc {
namespace detail {
template <class To, class Expected>
using enable_vector_target = asc::std::enable_if_t<asc::std::is_same_v<To, Expected>, int>;
}  // namespace detail

// Position tags select lanes in the narrower register. Keep the hardware layout and mask.
template <class To, class Position, detail::enable_vector_target<To, vector_half> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_float value, vector_bool active, Position pos) noexcept -> decltype(asc_float2half_rn(value, active, pos))
{
    return asc_float2half_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_float> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_half value, vector_bool active, Position pos) noexcept -> decltype(asc_half2float(value, active, pos))
{
    return asc_half2float(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_bfloat16_t> = 0>
__simd_callee__ inline auto numeric_convert(vector_float value, vector_bool active,
    Position pos) noexcept -> decltype(asc_float2bfloat16_rn(value, active, pos))
{
    return asc_float2bfloat16_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_float> = 0>
__simd_callee__ inline auto numeric_convert(vector_bfloat16_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_bfloat162float(value, active, pos))
{
    return asc_bfloat162float(value, active, pos);
}

template <class To, detail::enable_vector_target<To, vector_bfloat16_t> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_half value, vector_bool active) noexcept -> decltype(asc_half2bfloat16_rn(value, active))
{
    return asc_half2bfloat16_rn(value, active);
}

template <class To, detail::enable_vector_target<To, vector_half> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_bfloat16_t value, vector_bool active) noexcept -> decltype(asc_bfloat162half_rn(value, active))
{
    return asc_bfloat162half_rn(value, active);
}

template <class To, class Position, detail::enable_vector_target<To, vector_fp8_e4m3fn_t> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_float value, vector_bool active, Position pos) noexcept -> decltype(asc_float2e4m3_rn(value, active, pos))
{
    return asc_float2e4m3_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_float> = 0>
__simd_callee__ inline auto numeric_convert(vector_fp8_e4m3fn_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_e4m32float(value, active, pos))
{
    return asc_e4m32float(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_fp8_e5m2_t> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_float value, vector_bool active, Position pos) noexcept -> decltype(asc_float2e5m2_rn(value, active, pos))
{
    return asc_float2e5m2_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_float> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_fp8_e5m2_t value, vector_bool active, Position pos) noexcept -> decltype(asc_e5m22float(value, active, pos))
{
    return asc_e5m22float(value, active, pos);
}

// HiFloat8 uses the SDK round-to-nearest, ties-away mode (rna).
template <class To, class Position, detail::enable_vector_target<To, vector_hifloat8_t> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_float value, vector_bool active, Position pos) noexcept -> decltype(asc_float2hif8_rna(value, active, pos))
{
    return asc_float2hif8_rna(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_float> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_hifloat8_t value, vector_bool active, Position pos) noexcept -> decltype(asc_hif82float(value, active, pos))
{
    return asc_hif82float(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_hifloat8_t> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_half value, vector_bool active, Position pos) noexcept -> decltype(asc_half2hif8_rna(value, active, pos))
{
    return asc_half2hif8_rna(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_half> = 0>
__simd_callee__ inline auto numeric_convert(
    vector_hifloat8_t value, vector_bool active, Position pos) noexcept -> decltype(asc_hif82half(value, active, pos))
{
    return asc_hif82half(value, active, pos);
}

// FP4 is available as pairs in a byte, with BF16 as the wider operand.
template <class To, class Position, detail::enable_vector_target<To, vector_fp4x2_e2m1_t> = 0>
__simd_callee__ inline auto numeric_convert(vector_bfloat16_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_bfloat162e2m1x2_rn(value, active, pos))
{
    return asc_bfloat162e2m1x2_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_bfloat16_t> = 0>
__simd_callee__ inline auto numeric_convert(vector_fp4x2_e2m1_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_e2m1x22bfloat16(value, active, pos))
{
    return asc_e2m1x22bfloat16(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_fp4x2_e1m2_t> = 0>
__simd_callee__ inline auto numeric_convert(vector_bfloat16_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_bfloat162e1m2x2_rn(value, active, pos))
{
    return asc_bfloat162e1m2x2_rn(value, active, pos);
}

template <class To, class Position, detail::enable_vector_target<To, vector_bfloat16_t> = 0>
__simd_callee__ inline auto numeric_convert(vector_fp4x2_e1m2_t value, vector_bool active,
    Position pos) noexcept -> decltype(asc_e1m2x22bfloat16(value, active, pos))
{
    return asc_e1m2x22bfloat16(value, active, pos);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_types_vector_float_h
