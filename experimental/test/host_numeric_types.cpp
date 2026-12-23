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

#include <asc/numeric_types>

#include <type_traits>
#include "numeric_types/scalar_checks.h"

#ifndef asc_stl_lib_experimental_numeric_types
#error "Expected the experimental <asc/numeric_types>"
#endif

namespace {

using asc::rounding_mode;
using asc::saturation_mode;

static_assert(sizeof(asc::float16) == 2 && sizeof(asc::bfloat16) == 2);
static_assert(std::is_trivial_v<asc::float16> && std::is_trivial_v<asc::float4_e2m1x2>);
static_assert(asc::numeric_format_traits<asc::float4_e2m1x2>::bits == 4);
static_assert(asc::numeric_format_traits<asc::float4_e2m1x2>::lanes == 2);
static_assert(asc::numeric_format_traits<asc::float4_e2m1x2>::storage_bits == 8);
static_assert(!asc::numeric_format_traits<asc::float16>::has_native_type);
static_assert(!asc::numeric_format_traits<asc::int4x2>::has_native_type);
static_assert(asc::to_bits(asc::from_bits<asc::float16>(0x3d00)) == 0x3d00);

constexpr auto packed = asc::pack_elements<asc::float4_e2m1x2>(13, 7);
static_assert(asc::to_bits(packed) == 0x7d);
static_assert(asc::unpack_element(packed, 0) == 13 && asc::unpack_element(packed, 1) == 7);

static_assert(asc::is_numeric_conversion_supported_v<asc::float16, float>);
static_assert(asc::is_numeric_conversion_supported_v<float, asc::bfloat16>);
static_assert(asc::is_numeric_conversion_supported_v<asc::float8_e4m3fn, float>);
static_assert(asc::is_numeric_conversion_supported_v<float, asc::float8_e5m2>);
static_assert(asc::to_bits(asc::from_bits<asc::float8_e4m3fn>(0xff)) == 0xff);
static_assert(asc::to_bits(asc::float8_e8m0{}) == 0);
static_assert(!asc::is_numeric_conversion_supported_v<asc::int4, asc::std::int32_t, rounding_mode::toward_zero,
              saturation_mode::finite>);
static_assert(!asc::is_numeric_conversion_supported_v<asc::std::int32_t, asc::int4, rounding_mode::nearest_even,
              saturation_mode::finite>);
static_assert(asc::is_numeric_conversion_supported_v<asc::float8_e8m0, float>);
static_assert(asc::is_numeric_conversion_supported_v<float, asc::hifloat8>);
static_assert(!asc::is_numeric_conversion_supported_v<asc::int4, asc::std::int32_t>);
static_assert(asc::is_numeric_conversion_supported_v<asc::int4, asc::std::int32_t, rounding_mode::nearest_even,
    saturation_mode::finite>);

}  // namespace

int main()
{
    using integer = asc::std::int32_t;
    for (integer x = -9; x <= 8; ++x) {
        const auto q = asc::numeric_convert<asc::int4, rounding_mode::nearest_even, saturation_mode::finite>(x);
        const auto expected = x < -8 ? -8 : (x > 7 ? 7 : x);
        if (asc::numeric_convert<integer>(q) != expected || asc::to_bits(q) != (static_cast<unsigned>(expected) & 15)) {
            return 1;
        }
    }
    if (!scalar_checks::known_values())
        return 2;
    for (unsigned i = 0; i < 256; ++i)
        if (!scalar_checks::check_code(i))
            return 3;
    for (unsigned i = 0; i < 65536; ++i)
        if (!scalar_checks::round_trip<asc::float16>(i) || !scalar_checks::round_trip<asc::bfloat16>(i))
            return 4;
    return 0;
}
