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

#ifndef asc_stl_lib_experimental_simd_types_vector_mask_h
#define asc_stl_lib_experimental_simd_types_vector_mask_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "vector_value.h"

namespace asc {
#if asc_stl_lib_experimental_simd_types_registers
namespace detail {

template <class T>
using predicate_word_t = asc::std::conditional_t<sizeof(T) == 2, asc::std::uint16_t, asc::std::uint32_t>;

template <class Word, class Bits>
__simd_callee__ auto& mask_register(Bits& bits) noexcept
{
    if constexpr (asc::std::is_same_v<Bits, native_register_t<Word>>) {
        return bits;
    } else {
        static_assert(asc::std::is_same_v<Word, typename Bits::ActualT>, "mask register width must match T");
        return bits.reg[0];
    }
}

}  // namespace detail

template <class T>
[[nodiscard]] __simd_callee__ inline vector_mask next_mask(unsigned& remaining) noexcept
{
    return detail::register_access::make_mask(AscendC::Reg::UpdateMask<detail::register_element_t<T>>(remaining));
}

template <class T>
[[nodiscard]] __simd_callee__ inline vector_mask first_n_mask(unsigned count) noexcept
{
    return next_mask<T>(count);
}

template <class T, class Bits>
__simd_callee__ inline void mask_bits(vector_mask in, Bits& out) noexcept
{
    static_assert(sizeof(T) == 2 || sizeof(T) == 4, "mask_bits requires 16-bit or 32-bit lanes");
    using Word = detail::predicate_word_t<T>;
    auto& bits = detail::mask_register<Word>(out);
    asc_duplicate_scalar(bits, Word{0});
    asc_duplicate_scalar(bits, Word{1}, detail::register_access::get(in));
}

template <class T, class Bits>
[[nodiscard]] __simd_callee__ inline vector_mask mask_from_bits(Bits bits) noexcept
{
    static_assert(sizeof(T) == 2 || sizeof(T) == 4, "mask_from_bits requires 16-bit or 32-bit lanes");
    using Word = detail::predicate_word_t<T>;
    const auto lanes = detail::mask_register<Word>(bits);
    const auto all = AscendC::Reg::CreateMask<Word>();
    detail::native_register_t<Word> ones, zeros, selected;
    asc_duplicate_scalar(ones, Word{1});
    asc_duplicate_scalar(zeros, Word{0});
    asc_and(selected, lanes, ones, all);
    vector_bool result;
    asc_ne(result, selected, zeros, all);
    return detail::register_access::make_mask(result);
}

template <class F>
__simd_callee__ inline void with_mask(vector_mask mask, F&& operation) noexcept
{
    static_cast<F&&>(operation)(mask);
}

#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_simd_types_vector_mask_h
