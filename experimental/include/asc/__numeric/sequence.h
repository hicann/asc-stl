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

#ifndef asc_stl_lib_experimental_numeric_sequence_h
#define asc_stl_lib_experimental_numeric_sequence_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__memory/vector_access.h"

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_value<T> iota_values(T first, T step, vector_mask active) noexcept
{
    detail::native_register_t<T> indices, values, result;
    if constexpr (asc::std::is_same_v<T, asc::std::uint16_t> || asc::std::is_same_v<T, asc::std::uint32_t>) {
        indices = detail::consecutive_indices<T>();
    } else {
        asc_arange(indices, T{0});
    }
    const auto mask = detail::register_access::get(active);
    asc_mul_scalar(values, indices, step, mask);
    asc_add_scalar(result, values, first, mask);
    return detail::register_access::make<T>(result);
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_sequence_h
