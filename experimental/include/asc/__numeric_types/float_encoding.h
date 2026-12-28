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

#ifndef asc_stl_lib_experimental_numeric_types_float_encoding_h
#define asc_stl_lib_experimental_numeric_types_float_encoding_h

#include <asc/__detail/precondition.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/bit>

#include "bits.h"

namespace asc::detail {
using fp_word = asc::std::uint32_t;

// The largest finite magnitude and sign position describe both IEEE and
// finite-only encodings. E1M2 has bias 1 and a step of 1/4 throughout.
template <unsigned Sign, unsigned Mantissa, int Bias, unsigned Max>
struct binary_layout {
    static constexpr unsigned sign = Sign;
    static constexpr unsigned fraction = Mantissa;
    static constexpr int bias = Bias;
    static constexpr unsigned largest = Max;
};

template <class T>
struct binary_encoding;
template <>
struct binary_encoding<float16> : binary_layout<0x8000, 10, 15, 0x7bff> {};
template <>
struct binary_encoding<bfloat16> : binary_layout<0x8000, 7, 127, 0x7f7f> {};
template <>
struct binary_encoding<float8_e4m3fn> : binary_layout<0x80, 3, 7, 0x7e> {};
template <>
struct binary_encoding<float8_e5m2> : binary_layout<0x80, 2, 15, 0x7b> {};
template <>
struct binary_encoding<float4_e2m1> : binary_layout<8, 1, 1, 7> {};
template <>
struct binary_encoding<float4_e1m2> : binary_layout<8, 2, 1, 7> {};

template <rounding_mode R>
asc_stl_lib_api unsigned round_significand(unsigned sig, unsigned shift, bool negative)
{
    // All inputs have at most 24 significant bits. Avoid oversized shifts
    // for tiny values, including float subnormals.
    const unsigned truncated = shift >= 32 ? 0 : sig >> shift;
    const unsigned lost = shift >= 32 ? sig : sig & ((1u << shift) - 1);
    if constexpr (R == rounding_mode::nearest_even) {
        if (shift > 24)
            return 0;
        const unsigned half_way = 1u << (shift - 1);
        return truncated + (lost > half_way || (lost == half_way && (truncated & 1)));
    }
    return truncated + (lost && (negative ? R == rounding_mode::toward_negative : R == rounding_mode::toward_positive));
}

template <class T, rounding_mode R, saturation_mode S>
asc_stl_lib_api unsigned encode_binary(fp_word bits)
{
    using F = binary_encoding<T>;
    const unsigned sign = bits >> 31 ? F::sign : 0;
    const unsigned exp = (bits >> 23) & 255;
    const unsigned frac = bits & 0x7fffff;
    constexpr bool finite = S == saturation_mode::finite || F::sign == 8;
    constexpr bool e4 = asc::std::is_same_v<T, float8_e4m3fn>;
    constexpr unsigned nan = e4 ? 127 : F::largest + 1 + (1u << (F::fraction - 1));
    if (exp == 255) {
        if (frac)
            return finite ? 0 : sign | nan;
        return sign | (finite ? F::largest : F::largest + 1);
    }
    const int e = (exp ? static_cast<int>(exp) - 127 : -126) + F::bias;
    const unsigned shift = 23 - F::fraction + (e > 0 ? 0 : 1 - e);
    const unsigned sig = frac | (exp ? 0x800000 : 0);
    unsigned magnitude = round_significand<R>(sig, shift, sign != 0);
    if (e > 0)
        magnitude += static_cast<unsigned>(e - 1) << F::fraction;
    if (magnitude > F::largest) {
        const bool clamp = finite || R == rounding_mode::toward_zero ||
            (sign ? R == rounding_mode::toward_positive : R == rounding_mode::toward_negative);
        magnitude = F::largest + !clamp;
    }
    return sign | magnitude;
}

template <class T>
asc_stl_lib_api fp_word decode_binary(unsigned code)
{
    using F = binary_encoding<T>;
    const unsigned sign = (code & F::sign) ? 0x80000000u : 0;
    unsigned mag = code & (F::sign - 1);
    if (!mag)
        return sign;
    if (mag > F::largest)
        return sign | ((mag == F::largest + 1 && F::largest != 126) ? 0x7f800000u : 0x7fc00000u);
    if constexpr (asc::std::is_same_v<T, bfloat16>)
        return code << 16;
    constexpr unsigned unit = 1u << F::fraction;
    int e = static_cast<int>(mag >> F::fraction);
    if (!e) {
        e = 1;
        while (mag < unit) {
            mag <<= 1;
            --e;
        }
    }
    return sign | (static_cast<unsigned>(e - F::bias + 127) << 23) | ((mag % unit) << (23 - F::fraction));
}

// E8M0 has neither a sign nor a zero. Use an unsigned scale, with 255
// reserved for NaN. Midpoints are measured in value space.
template <rounding_mode R, saturation_mode S>
asc_stl_lib_api unsigned encode_scale(fp_word bits)
{
    const unsigned mag = bits & 0x7fffffffu;
    if ((bits >> 31 && mag) || mag > 0x7f800000u)
        return 255;
    unsigned e = mag >> 23;
    const unsigned f = mag & 0x7fffff;
    if (!e) {
        if constexpr (R == rounding_mode::toward_positive)
            return f > 0x400000;
        return R == rounding_mode::nearest_even && f > 0x600000;
    }
    if constexpr (R == rounding_mode::toward_positive)
        e += f != 0;
    if constexpr (R == rounding_mode::nearest_even)
        e += f > 0x400000 || (f == 0x400000 && (e & 1));
    return e >= 255 ? (S == saturation_mode::finite ? 254 : 255) : e;
}

// HiFloat8 uses a signed exponent whose prefix also selects the fraction
// width. Magnitudes 1..7 represent the isolated powers 2^-22 .. 2^-16.
asc_stl_lib_api fp_word decode_hif(unsigned code)
{
    const unsigned mag = code & 127;
    const unsigned sign = (code & 128) << 24;
    if (!mag)
        return sign ? 0x7fc00000u : 0;
    if (mag == 0x6f)
        return sign | 0x7f800000u;
    if (mag < 8)
        return sign | ((mag + 104) << 23);
    const unsigned n = mag < 64 ? 3 : (mag < 96 ? 2 : 1);
    const unsigned leading = mag < 16 ? 0 : (mag < 32 ? 1 : (mag < 64 ? 2 : (mag < 96 ? 4 : 8)));
    const unsigned raw = mag >> n;
    const int e = leading ? static_cast<int>(leading | (raw & (leading - 1))) : 0;
    const unsigned exponent = static_cast<unsigned>(127 + ((raw & leading) ? -e : e));
    return sign | (exponent << 23) | ((mag & ((1u << n) - 1)) << (23 - n));
}

asc_stl_lib_api unsigned pack_hif_significand(unsigned sign, int e, unsigned m)
{
    const unsigned a = static_cast<unsigned>(e < 0 ? -e : e);
    if (!a)
        return sign | 8 | m;
    const unsigned n = a < 4 ? 3 : (a < 8 ? 2 : 1);
    const unsigned base = a < 2 ? 1 : (a < 4 ? 2 : (a < 8 ? 4 : 8));
    const unsigned prefix = base == 1 ? 16 : (base == 2 ? 32 : (base == 4 ? 64 : 96));
    return sign | prefix | ((a - base + (e < 0 ? base : 0)) << n) | m;
}

template <saturation_mode S>
asc_stl_lib_api unsigned encode_hif(fp_word bits)
{
    const unsigned sign = (bits >> 31) << 7;
    const unsigned mag = bits & 0x7fffffffu;
    if (mag > 0x7f800000u)
        return 0x80;
    if (mag <= (104u << 23))
        return 0;
    if (mag > 0x47000000u && (S == saturation_mode::finite || mag > 0x47200000u))
        return sign | (S == saturation_mode::finite ? 0x6eu : 0x6fu);
    int e = static_cast<int>(mag >> 23) - 127;
    const unsigned frac = mag & 0x7fffff;
    if (e == -23)
        return sign | 1u;
    if (e < -15) {
        const unsigned code = static_cast<unsigned>(e + 23) + (frac > 0x400000 || (frac == 0x400000 && (e & 1)));
        return sign | (code == 8 ? 0x7eu : (code ? code : 1u));
    }
    const int abs_exp = e < 0 ? -e : e;
    const unsigned n = abs_exp < 4 ? 3 : (abs_exp < 8 ? 2 : 1);
    unsigned m = round_significand<rounding_mode::nearest_even>(frac, 23 - n, false);
    if (m == (1u << n)) {
        ++e;
        m = 0;
    }
    return pack_hif_significand(sign, e, m);
}

template <class T, rounding_mode R, saturation_mode S>
asc_stl_lib_api T narrow_float(float value)
{
    const auto bits = asc::std::bit_cast<fp_word>(value);
    if constexpr (asc::std::is_same_v<T, float8_e8m0>)
        return from_bits<T>(encode_scale<R, S>(bits));
    else if constexpr (asc::std::is_same_v<T, hifloat8>)
        return from_bits<T>(encode_hif<S>(bits));
    else
        return from_bits<T>(encode_binary<T, R, S>(bits));
}

template <class T>
asc_stl_lib_api float widen_float(T x)
{
    const unsigned code = to_bits(x);
    fp_word raw;
    if constexpr (asc::std::is_same_v<T, float8_e8m0>)
        raw = code == 255 ? 0x7fc00000u : (code ? code << 23 : 0x400000u);
    else if constexpr (asc::std::is_same_v<T, hifloat8>)
        raw = decode_hif(code);
    else
        raw = decode_binary<T>(code);
    return asc::std::bit_cast<float>(raw);
}
}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_numeric_types_float_encoding_h
