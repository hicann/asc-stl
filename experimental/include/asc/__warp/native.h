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

#ifndef asc_stl_lib_experimental_warp_native_h
#define asc_stl_lib_experimental_warp_native_h

#include "../__detail/config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "lane_mask.h"
#include <asc/std/cstdint>
#include <asc/std/bit>
#include <asc/std/type_traits>
#if asc_stl_lib_experimental_device
#include <simt_api/device_warp_functions.h>
#endif

namespace asc {
#if asc_stl_lib_experimental_device

namespace detail {

template <class T>
asc_stl_lib_experimental_simt_fn inline T shuffle_at(T data, int lane) noexcept
{
    if constexpr (sizeof(T) == 8) {
        const auto bits = asc::std::bit_cast<asc::std::uint64_t>(data);
        return asc::std::bit_cast<T>(asc_shfl(bits, lane));
    } else if constexpr (asc::std::is_same_v<T, bool>) {
        return asc_shfl(static_cast<unsigned>(data), lane) != 0;
    } else {
        return asc_shfl(data, lane);
    }
}

}  // namespace detail
#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_warp_native_h
