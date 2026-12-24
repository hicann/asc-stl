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

#ifndef asc_stl_lib_experimental_numeric_register_cast_h
#define asc_stl_lib_experimental_numeric_register_cast_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/numeric_types>
#include "../__simd_types/vector_mask.h"

#if asc_stl_lib_experimental_registers
namespace asc {

namespace detail {

// CANN 9.2 exposes a typed family for each conversion. Append the position
// argument only for instructions which select one of two or four layouts.
#define asc_stl_lib_experimental_detail_cast_apply_exact(fn) fn(dst, src, mask, position...)
#define asc_stl_lib_experimental_detail_cast_apply_rounded(fn, apply) \
    if constexpr (R == rounding_mode::toward_zero) {                  \
        apply(fn##_rz);                                               \
    } else if constexpr (R == rounding_mode::toward_negative) {       \
        apply(fn##_rd);                                               \
    } else if constexpr (R == rounding_mode::toward_positive) {       \
        apply(fn##_ru);                                               \
    } else {                                                          \
        apply(fn##_rn);                                               \
    }

#define asc_stl_lib_experimental_detail_cast_apply_saturated(fn)    \
    if constexpr (S == saturation_mode::finite) {                   \
        asc_stl_lib_experimental_detail_cast_apply_exact(fn##_sat); \
    } else {                                                        \
        asc_stl_lib_experimental_detail_cast_apply_exact(fn);       \
    }
#define asc_stl_lib_experimental_detail_cast_mode_exact(fn)                                                        \
    static_assert(R == rounding_mode::nearest_even && S == saturation_mode::none, "unsupported 950 cast options"); \
    asc_stl_lib_experimental_detail_cast_apply_exact(fn)
#define asc_stl_lib_experimental_detail_cast_mode_exact_sat(fn)                       \
    static_assert(R == rounding_mode::nearest_even, "unsupported 950 cast rounding"); \
    asc_stl_lib_experimental_detail_cast_apply_saturated(fn)
#define asc_stl_lib_experimental_detail_cast_mode_rounded(fn)                     \
    static_assert(S == saturation_mode::none, "unsupported 950 cast saturation"); \
    asc_stl_lib_experimental_detail_cast_apply_rounded(fn, asc_stl_lib_experimental_detail_cast_apply_exact)
#define asc_stl_lib_experimental_detail_cast_mode_rounded_sat(fn) \
    asc_stl_lib_experimental_detail_cast_apply_rounded(fn, asc_stl_lib_experimental_detail_cast_apply_saturated)

#define asc_stl_lib_experimental_register_conversion(Dst, Src, fn, mode)                                             \
    template <rounding_mode R, saturation_mode S, class... Position>                                                 \
    __simd_callee__ inline void register_convert(Dst& dst, Src src, vector_bool mask, Position... position) noexcept \
    {                                                                                                                \
        asc_stl_lib_experimental_detail_cast_mode_##mode(fn);                                                        \
    }

asc_stl_lib_experimental_register_conversion(vector_float, vector_bfloat16_t, asc_bfloat162float, exact)
asc_stl_lib_experimental_register_conversion(vector_fp4x2_e1m2_t, vector_bfloat16_t, asc_bfloat162e1m2x2, rounded)
asc_stl_lib_experimental_register_conversion(vector_fp4x2_e2m1_t, vector_bfloat16_t, asc_bfloat162e2m1x2, rounded)
asc_stl_lib_experimental_register_conversion(vector_half, vector_bfloat16_t, asc_bfloat162half, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_bfloat16_t, asc_bfloat162int32, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_bfloat16_t, vector_float, asc_float2bfloat16, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_fp8_e4m3fn_t, vector_float, asc_float2e4m3_rn, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_fp8_e5m2_t, vector_float, asc_float2e5m2_rn, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_half, vector_float, asc_float2half, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_float, asc_float2int16, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_float, asc_float2int32, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int64_t, vector_float, asc_float2int64, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_bfloat16_t, vector_fp4x2_e1m2_t, asc_e1m2x22bfloat16, exact)
asc_stl_lib_experimental_register_conversion(vector_bfloat16_t, vector_fp4x2_e2m1_t, asc_e2m1x22bfloat16, exact)
asc_stl_lib_experimental_register_conversion(vector_float, vector_fp8_e4m3fn_t, asc_e4m32float, exact)
asc_stl_lib_experimental_register_conversion(vector_float, vector_fp8_e5m2_t, asc_e5m22float, exact)
asc_stl_lib_experimental_register_conversion(vector_bfloat16_t, vector_half, asc_half2bfloat16, rounded)
asc_stl_lib_experimental_register_conversion(vector_float, vector_half, asc_half2float, exact)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_half, asc_half2int16, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_half, asc_half2int32, rounded)
asc_stl_lib_experimental_register_conversion(vector_int4x2_t, vector_half, asc_half2int4x2, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_int8_t, vector_half, asc_half2int8, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_uint8_t, vector_half, asc_half2uint8, rounded_sat)
asc_stl_lib_experimental_register_conversion(vector_float, vector_hifloat8_t, asc_hif82float, exact)
asc_stl_lib_experimental_register_conversion(vector_half, vector_hifloat8_t, asc_hif82half, exact)
asc_stl_lib_experimental_register_conversion(vector_float, vector_int16_t, asc_int162float, exact)
asc_stl_lib_experimental_register_conversion(vector_half, vector_int16_t, asc_int162half, rounded)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_int16_t, asc_int162int32, exact)
asc_stl_lib_experimental_register_conversion(vector_uint32_t, vector_int16_t, asc_int162uint32, exact)
asc_stl_lib_experimental_register_conversion(vector_uint8_t, vector_int16_t, asc_int162uint8, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_float, vector_int32_t, asc_int322float, rounded)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_int32_t, asc_int322int16, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_int64_t, vector_int32_t, asc_int322int64, exact)
asc_stl_lib_experimental_register_conversion(vector_uint16_t, vector_int32_t, asc_int322uint16, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_uint8_t, vector_int32_t, asc_int322uint8, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_bfloat16_t, vector_int4x2_t, asc_int4x22bfloat16, exact)
asc_stl_lib_experimental_register_conversion(vector_half, vector_int4x2_t, asc_int4x22half, exact)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_int4x2_t, asc_int4x22int16, exact)
asc_stl_lib_experimental_register_conversion(vector_float, vector_int64_t, asc_int642float, rounded)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_int64_t, asc_int642int32, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_half, vector_int8_t, asc_int82half, exact)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_int8_t, asc_int82int16, exact)
asc_stl_lib_experimental_register_conversion(vector_int32_t, vector_int8_t, asc_int82int32, exact)
asc_stl_lib_experimental_register_conversion(vector_uint32_t, vector_uint16_t, asc_uint162uint32, exact)
asc_stl_lib_experimental_register_conversion(vector_uint8_t, vector_uint16_t, asc_uint162uint8, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_int16_t, vector_uint32_t, asc_uint322int16, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_uint16_t, vector_uint32_t, asc_uint322uint16, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_uint8_t, vector_uint32_t, asc_uint322uint8, exact_sat)
asc_stl_lib_experimental_register_conversion(vector_half, vector_uint8_t, asc_uint82half, exact)
asc_stl_lib_experimental_register_conversion(vector_uint16_t, vector_uint8_t, asc_uint82uint16, exact)
asc_stl_lib_experimental_register_conversion(vector_uint32_t, vector_uint8_t, asc_uint82uint32, exact)

#undef asc_stl_lib_experimental_register_conversion
#undef asc_stl_lib_experimental_detail_cast_mode_rounded_sat
#undef asc_stl_lib_experimental_detail_cast_mode_rounded
#undef asc_stl_lib_experimental_detail_cast_mode_exact_sat
#undef asc_stl_lib_experimental_detail_cast_mode_exact
#undef asc_stl_lib_experimental_detail_cast_apply_saturated
#undef asc_stl_lib_experimental_detail_cast_apply_rounded
#undef asc_stl_lib_experimental_detail_cast_apply_exact

template <class T>
inline constexpr unsigned register_element_bits = asc::std::is_same_v<T, ::int4x2_t> ||
        asc::std::is_same_v<T, ::fp4x2_e1m2_t> || asc::std::is_same_v<T, ::fp4x2_e2m1_t> ?
    4 :
    sizeof(T) * 8;

}  // namespace detail

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none,
    class From>
__simd_callee__ inline vector_value<To> vector_cast(vector_value<From> src, unsigned part, vector_mask active) noexcept
{
    using Dst = detail::register_element_t<To>;
    using Src = detail::register_element_t<From>;
    constexpr unsigned dst_bits = detail::register_element_bits<Dst>;
    constexpr unsigned src_bits = detail::register_element_bits<Src>;
    constexpr unsigned parts = dst_bits > src_bits ? dst_bits / src_bits : src_bits / dst_bits;
    auto input = detail::register_access::get(src);
    auto mask = detail::register_access::get(active);
    detail::native_register_t<To> output;
    if constexpr (parts == 1) {
        detail::register_convert<R, S>(output, input, mask);
    } else if constexpr (parts == 2) {
        if (part == 0) {
            detail::register_convert<R, S>(output, input, mask, ASC_POSITION_EVEN);
        } else if (part == 1) {
            detail::register_convert<R, S>(output, input, mask, ASC_POSITION_ODD);
        } else {
            return {};
        }
    } else {
        static_assert(parts == 4, "unsupported 950 register cast width");
        switch (part) {
            case 0:
                detail::register_convert<R, S>(output, input, mask, ASC_DISPERSE_FIRST_QUARTER);
                break;
            case 1:
                detail::register_convert<R, S>(output, input, mask, ASC_DISPERSE_SECOND_QUARTER);
                break;
            case 2:
                detail::register_convert<R, S>(output, input, mask, ASC_DISPERSE_THIRD_QUARTER);
                break;
            case 3:
                detail::register_convert<R, S>(output, input, mask, ASC_DISPERSE_FOURTH_QUARTER);
                break;
            default:
                return {};
        }
    }
    return detail::register_access::make<To>(output);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_register_cast_h
