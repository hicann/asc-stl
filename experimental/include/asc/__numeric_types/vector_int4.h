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

#ifndef asc_stl_lib_experimental_numeric_types_vector_int4_h
#define asc_stl_lib_experimental_numeric_types_vector_int4_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    !defined(__FAST_MATH__) && __has_include(<c_api/reg_compute/compute/reg_permute_sel.h>)
#include <c_api/asc_simd.h>

namespace asc {
namespace detail {

// BiSheng exposes INT4 pairs as either a signed-byte wrapper or a native vector.
template <class Packed = vector_int4x2_t>
__simd_callee__ inline Packed as_int4_pairs(vector_int8_t bytes) noexcept
{
    if constexpr (__is_class(Packed)) {
        Packed pairs;
        pairs = bytes;
        return pairs;
    } else {
        return (Packed)bytes;
    }
}

// Prefer the integer instruction when the SDK provides its position-tagged overload.
template <class Register>
__simd_callee__ inline auto narrow_int4_pairs(Register values, vector_bool active, int) noexcept
    -> decltype(asc_int162int4x2_sat(values, active, ASC_DISPERSE_FIRST_QUARTER))
{
    return asc_int162int4x2_sat(values, active, ASC_DISPERSE_FIRST_QUARTER);
}

// Every int16_t converts to finite half, and every in-range INT4 is exact.
template <class Register>
__simd_callee__ inline vector_int4x2_t narrow_int4_pairs(Register values, vector_bool active, long) noexcept
{
    auto halves = asc_int162half_rn(values, active);
    return asc_half2int4x2_rn_sat(halves, active, ASC_DISPERSE_FIRST_QUARTER);
}

}  // namespace detail

// A b32 mask selects 64 signed lanes. Each consecutive pair occupies one byte.
__simd_callee__ inline vector_int4x2_t pack_int4(vector_int32_t values, vector_bool active) noexcept
{
    auto even = asc_int322int16_sat(values, active, ASC_POSITION_EVEN);
    auto dense = (vector_int16_t)asc_pack_to_low((vector_uint32_t)even);
    unsigned lanes = 64;
    auto pairs = detail::narrow_int4_pairs(dense, asc_update_mask_b16(lanes), 0);
    // The first quarter tag places bytes at offsets 0, 4, 8, ... .
    auto bytes = asc_pack_to_low(asc_pack_to_low((vector_uint32_t)(vector_int8_t)pairs));
    unsigned count = 32;
    auto result = asc_select(bytes, asc_duplicate_scalar(uint8_t{0}), asc_update_mask_b8(count));
    return detail::as_int4_pairs((vector_int8_t)result);
}

// Read the first 32 packed bytes. Apply b32 selection after separating each pair.
__simd_callee__ inline vector_int32_t unpack_int4(vector_int4x2_t packed, vector_bool active) noexcept
{
    auto spaced = asc_unpack_lower(asc_unpack_lower((vector_uint8_t)(vector_int8_t)packed));
    packed = detail::as_int4_pairs((vector_int8_t)spaced);
    auto dense = asc_int4x22int16(packed, asc_create_mask_b8(PAT_ALL), ASC_DISPERSE_FIRST_QUARTER);
    vector_int16_t even, unused;
    asc_intlv(even, unused, dense, asc_duplicate_scalar(int16_t{0}));
    return asc_int162int32(even, active, ASC_POSITION_EVEN);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_types_vector_int4_h
