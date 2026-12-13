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

#ifndef asc_stl_lib_experimental_warp_groups_h
#define asc_stl_lib_experimental_warp_groups_h

#include "../__detail/config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "votes.h"
#if asc_stl_lib_experimental_simd
#include <type_traits>
#endif
#if asc_stl_lib_experimental_device
#include <simt_api/cooperative_groups.h>
#endif
#if asc_stl_lib_experimental_device
#include <simt_api/device_sync_functions.h>
#endif

namespace asc {
#if asc_stl_lib_experimental_device

asc_stl_lib_experimental_simt_fn inline lane_mask partition_active(bool predicate, lane_mask participants) noexcept
{
    const auto active = participants & active_mask();
    const auto yes = warp_ballot(predicate) & active;
    return predicate ? yes : active & ~yes;
}

[[nodiscard]] asc_stl_lib_experimental_simt_fn inline ::cooperative_groups::coalesced_group active_group() noexcept
{
    return ::cooperative_groups::coalesced_threads();
}

[[nodiscard]] asc_stl_lib_experimental_simt_fn inline ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::coalesced_group& parent, bool predicate) noexcept
{
    return ::cooperative_groups::binary_partition(parent, predicate);
}

template <unsigned Size, class Parent>
[[nodiscard]] asc_stl_lib_experimental_simt_fn inline ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::thread_block_tile<Size, Parent>& parent, bool predicate) noexcept
{
    static_assert(Size == 1 || Size == 2 || Size == 4 || Size == 8 || Size == 16 || Size == 32);
    return ::cooperative_groups::binary_partition(parent, predicate);
}

asc_stl_lib_experimental_simt_fn inline void warp_sync(lane_mask participants)
{
    auto parent = active_group();
    const bool selected = (participants & lane_mask::this_lane()).value() != 0;
    auto group = partition_group(parent, selected);
    if (selected) {
        group.sync();
    }
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_warp_groups_h
