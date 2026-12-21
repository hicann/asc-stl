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

#ifndef asc_stl_lib_experimental_cmath_integer_simt_h
#define asc_stl_lib_experimental_cmath_integer_simt_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/numeric_types>
#include <asc/std/bit>
namespace asc {
#if asc_stl_lib_experimental_device

template <unsigned Bits, bool High, class Packed, class Acc>
asc_stl_lib_experimental_simt_fn inline Acc dot_accumulate(Packed a, Packed b, Acc initial) noexcept
{
    static_assert(Bits == 8 || Bits == 16, "dot_accumulate supports 8-bit or 16-bit components");
    static_assert(
        detail::standard_integer<Packed> && detail::standard_integer<Acc> && sizeof(Packed) == 4 && sizeof(Acc) == 4,
        "expected packed 32-bit operands and accumulator");
    // The 16-bit form multiplies two halfwords of a by the selected two bytes of b.
    using Word = asc::std::uint32_t;
    Word sum = static_cast<Word>(initial);
    for (unsigned lane = 0; lane < 32 / Bits; ++lane) {
        const Word a_mask = (Word{1} << Bits) - 1;
        Word x = (static_cast<Word>(a) >> (lane * Bits)) & a_mask;
        const unsigned byte = lane + (Bits == 16 && High ? 2 : 0);
        Word y = (static_cast<Word>(b) >> (byte * 8)) & 0xffu;
        if constexpr (asc::std::is_signed_v<Packed>) {
            if (x & (Word{1} << (Bits - 1)))
                x |= ~a_mask;
            if (y & 0x80u)
                y |= ~0xffu;
        }
        sum += x * y;
    }
    return asc::std::bit_cast<Acc>(sum);
}

template <rounding_mode R, class T>
asc_stl_lib_experimental_simt_fn inline T integer_average(T a, T b) noexcept
{
    static_assert(detail::standard_integer<T>, "expected an integer");
    T whole = static_cast<T>(a / 2 + b / 2);
    const int remainder = static_cast<int>(a % 2) + static_cast<int>(b % 2);
    if (remainder == 2 || remainder == -2) {
        return static_cast<T>(whole + remainder / 2);
    }
    if constexpr (R == rounding_mode::toward_positive) {
        return static_cast<T>(whole + (remainder > 0));
    } else if constexpr (R == rounding_mode::toward_negative) {
        return static_cast<T>(whole - (remainder < 0));
    } else if constexpr (R == rounding_mode::nearest_even) {
        return static_cast<T>(whole + (whole % 2 != 0 ? remainder : 0));
    } else {
        return static_cast<T>(whole + (whole < 0 && remainder > 0) - (whole > 0 && remainder < 0));
    }
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_cmath_integer_simt_h
