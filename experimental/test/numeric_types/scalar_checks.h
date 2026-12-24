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

#ifndef asc_stl_lib_guard_experimental_test_numeric_types_scalar_checks_h
#define asc_stl_lib_guard_experimental_test_numeric_types_scalar_checks_h
#include <asc/numeric_types>

namespace scalar_checks {
using namespace asc;
using R = rounding_mode;
using S = saturation_mode;

template <class T>
CANN_ASC_STL_API bool matches(float x, unsigned expected)
{
    return to_bits(numeric_convert<T>(x)) == expected;
}
template <class T>
CANN_ASC_STL_API bool round_trip(unsigned raw)
{
    const float x = numeric_convert<float>(from_bits<T>(raw));
    const auto bits = asc::std::bit_cast<unsigned>(x);
    return (bits & 0x7fffffff) > 0x7f800000u || matches<T>(x, raw);
}

CANN_ASC_STL_API bool known_values()
{
    const auto f = asc::std::bit_cast<float>(0x7f800000u);
    const auto nan = asc::std::bit_cast<float>(0x7fc00000u);
    const auto packed = pack_elements<asc::float4_e2m1x2>(
        to_bits(numeric_convert<asc::float4_e2m1>(-6.0f)), to_bits(numeric_convert<asc::float4_e2m1>(1.5f)));
    return to_bits(packed) == 0x3f &&
        numeric_convert<float>(from_bits<asc::float4_e2m1>(unpack_element(packed, 0))) == -6 &&
        matches<asc::float16>(1.0f, 0x3c00) && matches<asc::bfloat16>(-1.0f, 0xbf80) &&
        matches<asc::float16>(0x1.002p0f, 0x3c00) && matches<asc::bfloat16>(0x1.01p0f, 0x3f80) &&
        to_bits(numeric_convert<asc::float16, R::toward_positive>(0x1.002p0f)) == 0x3c01 &&
        to_bits(numeric_convert<asc::bfloat16, R::toward_negative>(-0x1.01p0f)) == 0xbf81 &&
        matches<asc::float8_e4m3fn>(1, 0x38) && matches<asc::float8_e4m3fn>(1.0625f, 0x38) &&
        matches<asc::float8_e4m3fn>(1.1875f, 0x3a) && matches<asc::float8_e4m3fn>(448, 0x7e) &&
        matches<asc::float8_e4m3fn>(-0.0f, 128) && matches<asc::float8_e4m3fn>(0x1p-9f, 1) &&
        matches<asc::float8_e5m2>(57344, 0x7b) && matches<asc::float8_e5m2>(f, 0x7c) &&
        matches<asc::float8_e5m2>(0x1p-16f, 1) && matches<asc::float8_e5m2>(0x1p-17f, 0) &&
        to_bits(numeric_convert<asc::float8_e4m3fn, R::nearest_even, S::finite>(f)) == 126 &&
        to_bits(numeric_convert<asc::float8_e5m2, R::nearest_even, S::finite>(-f)) == 251 &&
        matches<asc::float8_e8m0>(1, 127) && matches<asc::float8_e8m0>(0, 0) && matches<asc::float8_e8m0>(-1, 255) &&
        matches<asc::float8_e8m0>(1.5f, 128) &&
        to_bits(numeric_convert<asc::float8_e8m0, R::toward_zero>(1.9f)) == 127 &&
        to_bits(numeric_convert<asc::float8_e8m0, R::toward_positive>(1.1f)) == 128 && matches<asc::hifloat8>(1, 8) &&
        matches<asc::hifloat8>(14, 0x2e) && matches<asc::hifloat8>(-0.5f, 0x98) &&
        matches<asc::hifloat8>(0x1p-22f, 1) && matches<asc::hifloat8>(0x1p-15f, 0x7e) &&
        matches<asc::hifloat8>(nan, 128) && matches<asc::hifloat8>(-f, 0xef) && matches<asc::hifloat8>(32768, 0x6e) &&
        matches<asc::float4_e2m1>(6, 7) && matches<asc::float4_e2m1>(5, 6) && matches<asc::float4_e1m2>(1.75f, 7) &&
        matches<asc::float4_e1m2>(-0.25f, 9) && matches<asc::float4_e1m2>(100, 7) &&
        to_bits(numeric_convert<asc::float8_e5m2>(from_bits<asc::float16>(0x3c00))) == 0x3c &&
        to_bits(numeric_convert<asc::bfloat16>(from_bits<asc::float4_e2m1>(0x7))) == 0x40c0;
}

CANN_ASC_STL_API bool check_code(unsigned i)
{
    return round_trip<asc::float8_e4m3fn>(i) && round_trip<asc::float8_e5m2>(i) && round_trip<asc::float8_e8m0>(i) &&
        round_trip<asc::hifloat8>(i) && round_trip<asc::float4_e2m1>(i & 15) && round_trip<asc::float4_e1m2>(i & 15);
}
}  // namespace scalar_checks
#endif
