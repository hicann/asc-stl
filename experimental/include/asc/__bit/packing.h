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

#ifndef asc_stl_lib_experimental_bit_packing_h
#define asc_stl_lib_experimental_bit_packing_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/simd_types>

namespace asc {
#if asc_stl_lib_experimental_registers

template <class To, class From>
__simd_callee__ inline vector_value<To> pack_bits(vector_value<From> source, unsigned part, vector_mask active) noexcept
{
    detail::native_register_t<To> result;
    const auto input = detail::register_access::get(source);
    if (part == 0) {
        asc_pack_to_low(result, input);
    } else {
        asc_pack_to_high(result, input);
    }
    detail::native_register_t<To> filtered;
    asc_copy(filtered, result, detail::register_access::get(active));
    return detail::register_access::make<To>(filtered);
}

template <class To, class From>
__simd_callee__ inline vector_value<To> unpack_bits(
    vector_value<From> source, unsigned part, vector_mask active) noexcept
{
    detail::native_register_t<To> result;
    const auto input = detail::register_access::get(source);
    if (part == 0) {
        asc_unpack_lower(result, input);
    } else {
        asc_unpack_upper(result, input);
    }
    detail::native_register_t<To> filtered;
    asc_copy(filtered, result, detail::register_access::get(active));
    return detail::register_access::make<To>(filtered);
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_bit_packing_h
