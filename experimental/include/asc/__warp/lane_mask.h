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

#ifndef asc_stl_lib_experimental_warp_lane_mask_h
#define asc_stl_lib_experimental_warp_lane_mask_h

#include "../__detail/config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/hierarchy>
#if asc_stl_lib_experimental_device
#include <simt_api/asc_simt.h>
#endif
#include <asc/std/bit>
#if asc_stl_lib_experimental_device
#include <simt_api/device_warp_functions.h>
#endif

namespace asc {

class lane_mask {
    unsigned bits_;

public:
    asc_stl_lib_experimental_host_device constexpr explicit lane_mask(unsigned bits = 0) noexcept : bits_(bits)
    {}
    asc_stl_lib_experimental_host_device constexpr unsigned value() const noexcept
    {
        return bits_;
    }
    asc_stl_lib_experimental_host_device constexpr explicit operator unsigned() const noexcept
    {
        return bits_;
    }
    asc_stl_lib_experimental_host_device static constexpr lane_mask all() noexcept
    {
        return lane_mask(~0u);
    }
    asc_stl_lib_experimental_host_device static constexpr lane_mask none() noexcept
    {
        return lane_mask();
    }
    asc_stl_lib_experimental_host_device constexpr bool operator==(lane_mask other) const noexcept
    {
        return bits_ == other.bits_;
    }
    asc_stl_lib_experimental_host_device constexpr bool operator!=(lane_mask other) const noexcept
    {
        return !(*this == other);
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask operator~() const noexcept
    {
        return lane_mask(~bits_);
    }

    asc_stl_lib_experimental_host_device constexpr lane_mask operator&(lane_mask other) const noexcept
    {
        return lane_mask(bits_ & other.bits_);
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask& operator&=(lane_mask other) noexcept
    {
        bits_ &= other.bits_;
        return *this;
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask operator|(lane_mask other) const noexcept
    {
        return lane_mask(bits_ | other.bits_);
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask& operator|=(lane_mask other) noexcept
    {
        bits_ |= other.bits_;
        return *this;
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask operator^(lane_mask other) const noexcept
    {
        return lane_mask(bits_ ^ other.bits_);
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask& operator^=(lane_mask other) noexcept
    {
        bits_ ^= other.bits_;
        return *this;
    }

    asc_stl_lib_experimental_host_device constexpr lane_mask operator<<(int amount) const noexcept
    {
        return amount >= 0 && amount < static_cast<int>(warp_size) ? lane_mask(bits_ << amount) : lane_mask();
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask& operator<<=(int amount) noexcept
    {
        *this = *this << amount;
        return *this;
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask operator>>(int amount) const noexcept
    {
        return amount >= 0 && amount < static_cast<int>(warp_size) ? lane_mask(bits_ >> amount) : lane_mask();
    }
    asc_stl_lib_experimental_host_device constexpr lane_mask& operator>>=(int amount) noexcept
    {
        *this = *this >> amount;
        return *this;
    }

#if asc_stl_lib_experimental_device
    asc_stl_lib_experimental_simt_fn static lane_mask this_lane() noexcept
    {
        return lane_mask(1u << lane_id());
    }
    asc_stl_lib_experimental_simt_fn static lane_mask all_less() noexcept
    {
        return lane_mask((1u << lane_id()) - 1);
    }
    asc_stl_lib_experimental_simt_fn static lane_mask all_less_equal() noexcept
    {
        return all_less() | this_lane();
    }
    asc_stl_lib_experimental_simt_fn static lane_mask all_greater() noexcept
    {
        return ~all_less_equal();
    }
    asc_stl_lib_experimental_simt_fn static lane_mask all_greater_equal() noexcept
    {
        return ~all_less();
    }
    asc_stl_lib_experimental_simt_fn static lane_mask all_not_equal() noexcept
    {
        return ~this_lane();
    }
#endif
};

#if asc_stl_lib_experimental_device

asc_stl_lib_experimental_simt_fn inline lane_mask active_mask() noexcept
{
    return lane_mask(asc_activemask());
}
asc_stl_lib_experimental_simt_fn inline unsigned active_count(lane_mask group) noexcept
{
    return static_cast<unsigned>(asc::std::popcount(group.value()));
}
asc_stl_lib_experimental_simt_fn inline unsigned active_rank(lane_mask group) noexcept
{
    return active_count(group & lane_mask::all_less());
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_warp_lane_mask_h
