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

#ifndef asc_stl_lib_experimental_warp_shuffle_h
#define asc_stl_lib_experimental_warp_shuffle_h

#include "../__detail/config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "native.h"

namespace asc {

template <class T>
struct warp_shuffle_result {
    T data;
    bool valid = false;
};

#if asc_stl_lib_experimental_device
namespace detail {

enum class shuffle_kind { index, up, down, xor_lane };

template <int Width, shuffle_kind Kind, class T>
asc_stl_lib_experimental_simt_fn warp_shuffle_result<T> shuffle_selected(T data, int argument, lane_mask mask) noexcept
{
    static_assert(Width > 0 && Width <= 32 && (Width & (Width - 1)) == 0);
    const int lane = static_cast<int>(lane_id());
    const int relative = lane % Width;
    int source = relative;
    bool valid = argument >= 0 && argument < Width;
    if (valid) {
        if constexpr (Kind == shuffle_kind::index) {
            source = argument;
        } else if constexpr (Kind == shuffle_kind::up) {
            source -= argument;
        } else if constexpr (Kind == shuffle_kind::down) {
            source += argument;
        } else {
            source ^= argument;
        }
        valid = source >= 0 && source < Width;
    }
    const int physical = lane - relative + (valid ? source : relative);
    const unsigned selected = (mask & active_mask()).value();
    valid = valid && ((selected >> lane) & 1u) != 0 && ((selected >> physical) & 1u) != 0;
    const T received = shuffle_at(data, valid ? physical : lane);
    return {valid ? received : data, valid};
}

}  // namespace detail

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<float> warp_shuffle_idx(
    float value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::index>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<int> warp_shuffle_idx(
    int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::index>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned int> warp_shuffle_idx(
    unsigned int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::index>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<long long> warp_shuffle_idx(
    long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::index>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned long long> warp_shuffle_idx(
    unsigned long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::index>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<float> warp_shuffle_up(
    float value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::up>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<int> warp_shuffle_up(
    int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::up>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned int> warp_shuffle_up(
    unsigned int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::up>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<long long> warp_shuffle_up(
    long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::up>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned long long> warp_shuffle_up(
    unsigned long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::up>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<float> warp_shuffle_down(
    float value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::down>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<int> warp_shuffle_down(
    int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::down>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned int> warp_shuffle_down(
    unsigned int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::down>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<long long> warp_shuffle_down(
    long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::down>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned long long> warp_shuffle_down(
    unsigned long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::down>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<float> warp_shuffle_xor(
    float value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::xor_lane>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<int> warp_shuffle_xor(
    int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::xor_lane>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned int> warp_shuffle_xor(
    unsigned int value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::xor_lane>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<long long> warp_shuffle_xor(
    long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::xor_lane>(value, lane, selected);
}

template <int Width = warp_size>
asc_stl_lib_experimental_simt_fn inline warp_shuffle_result<unsigned long long> warp_shuffle_xor(
    unsigned long long value, int lane, lane_mask selected) noexcept
{
    return detail::shuffle_selected<Width, detail::shuffle_kind::xor_lane>(value, lane, selected);
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_warp_shuffle_h
