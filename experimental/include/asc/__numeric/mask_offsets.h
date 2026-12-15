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

#ifndef asc_stl_lib_experimental_numeric_mask_offsets_h
#define asc_stl_lib_experimental_numeric_mask_offsets_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__memory/vector_access.h"

#if asc_stl_lib_experimental_registers
namespace asc {

template <class T>
__simd_callee__ inline vector_value<T> mask_offsets(vector_mask active) noexcept
{
    static_assert(asc::std::is_same_v<T, asc::std::uint16_t> || asc::std::is_same_v<T, asc::std::uint32_t>);
    using Native = detail::native_register_t<T>;
    const auto mask = detail::register_access::get(active);
    auto lanes = detail::consecutive_indices<T>();
    auto all = sizeof(T) == 2 ? asc_create_mask_b16(PAT_ALL) : asc_create_mask_b32(PAT_ALL);
    Native flags, sums;
    mask_bits<T>(active, flags);
    sums = flags;
    constexpr unsigned count = 256 / sizeof(T);
    for (unsigned stride = 1; stride < count; stride *= 2) {
        Native shift, indices, previous, added, next;
        asc_duplicate_scalar(shift, static_cast<T>(stride));
        asc_sub(indices, lanes, shift, all);
        asc_gather(previous, sums, indices);
        vector_bool valid;
        asc_ge(valid, lanes, shift, all);
        asc_add(added, sums, previous, all);
        asc_select(next, added, sums, valid);
        sums = next;
    }
    Native offset;
    asc_sub(offset, sums, flags, mask);
    return detail::register_access::make<T>(offset);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_mask_offsets_h
