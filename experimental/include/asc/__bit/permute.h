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

#ifndef asc_stl_lib_experimental_bit_permute_h
#define asc_stl_lib_experimental_bit_permute_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/config.h"
#include <asc/std/cstdint>
#if asc_stl_lib_experimental_device
#include <simt_api/device_functions.h>
#endif

namespace asc {

#if asc_stl_lib_experimental_device
asc_stl_lib_experimental_simt_fn inline asc::std::uint32_t byte_permute(
    asc::std::uint32_t x, asc::std::uint32_t y, asc::std::uint32_t selector) noexcept
{
    return __byte_perm(x, y, selector);
}
asc_stl_lib_experimental_simt_fn inline asc::std::uint32_t funnel_shift_left(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept
{
    const auto n = clamp ? (shift > 32 ? 32u : shift) : (shift & 31u);
    return n == 32 ? lo : (n == 0 ? hi : static_cast<asc::std::uint32_t>((hi << n) | (lo >> (32 - n))));
}
asc_stl_lib_experimental_simt_fn inline asc::std::uint32_t funnel_shift_right(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept
{
    const auto n = clamp ? (shift > 32 ? 32u : shift) : (shift & 31u);
    return n == 32 ? hi : (n == 0 ? lo : static_cast<asc::std::uint32_t>((lo >> n) | (hi << (32 - n))));
}
#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_bit_permute_h
