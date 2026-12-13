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

#ifndef asc_stl_lib_experimental_warp_collectives_h
#define asc_stl_lib_experimental_warp_collectives_h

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
#if asc_stl_lib_experimental_device
namespace detail {

template <class T>
asc_stl_lib_experimental_simt_fn bool same_bits(T a, T b) noexcept
{
    if constexpr (asc::std::is_same_v<T, float>) {
        return asc::std::bit_cast<unsigned>(a) == asc::std::bit_cast<unsigned>(b);
    } else {
        return a == b;
    }
}

template <class T>
asc_stl_lib_experimental_simt_fn lane_mask match_selected(T data, lane_mask mask) noexcept
{
    const unsigned selected = (active_mask() & mask).value();
    unsigned matches = 0;
    for (unsigned remaining = selected; remaining != 0; remaining &= remaining - 1) {
        const int source = static_cast<int>(asc::std::countr_zero(remaining));
        if (same_bits(data, shuffle_at(data, source))) {
            matches |= 1u << source;
        }
    }
    return (mask & lane_mask::this_lane()).value() != 0 ? lane_mask(matches) : lane_mask();
}

enum class reduce_kind { sum, minimum, maximum };

template <reduce_kind Kind, class T>
asc_stl_lib_experimental_simt_fn T reduce(T value) noexcept
{
    using Accumulator = asc::std::conditional_t<asc::std::is_same_v<T, int> && Kind == reduce_kind::sum, long long, T>;
    Accumulator result{};
    bool initialized = false;
    for (unsigned pending = active_mask().value(); pending; pending &= pending - 1) {
        const T fetched = shuffle_at(value, static_cast<int>(asc::std::countr_zero(pending)));
        if constexpr (Kind == reduce_kind::sum) {
            if (initialized) {
                result += static_cast<Accumulator>(fetched);
            } else {
                result = static_cast<Accumulator>(fetched);
                initialized = true;
            }
        } else {
            if constexpr (asc::std::is_same_v<T, float>) {
                const unsigned bits = asc::std::bit_cast<unsigned>(fetched);
                if ((bits & 0x7fffffffu) > 0x7f800000u) {
                    continue;
                }
                if (initialized && (bits & 0x7fffffffu) == 0 && result == 0.f) {
                    const unsigned previous = asc::std::bit_cast<unsigned>(result);
                    result =
                        asc::std::bit_cast<float>(Kind == reduce_kind::minimum ? previous | bits : previous & bits);
                    continue;
                }
            }
            if (!initialized || (Kind == reduce_kind::minimum ? fetched < result : fetched > result)) {
                result = fetched;
                initialized = true;
            }
        }
    }
    if constexpr (asc::std::is_same_v<T, float> && Kind != reduce_kind::sum) {
        if (!initialized) {
            return asc::std::bit_cast<float>(0x7fc00000u);
        }
    }
    return static_cast<T>(result);
}

}  // namespace detail

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(bool value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(bool value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(float value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(float value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(int value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(int value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(unsigned int value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(unsigned int value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(long long value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(long long value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline lane_mask warp_match_any(unsigned long long value, lane_mask selected) noexcept
{
    return detail::match_selected(value, selected);
}

asc_stl_lib_experimental_simt_fn inline bool warp_match_all(unsigned long long value, lane_mask selected) noexcept
{
    const auto matches = detail::match_selected(value, selected);
    return matches.value() != 0 && matches == selected;
}

asc_stl_lib_experimental_simt_fn inline float warp_reduce_add(float value) noexcept
{
    return detail::reduce<detail::reduce_kind::sum>(value);
}

asc_stl_lib_experimental_simt_fn inline int warp_reduce_add(int value) noexcept
{
    return detail::reduce<detail::reduce_kind::sum>(value);
}

asc_stl_lib_experimental_simt_fn inline unsigned int warp_reduce_add(unsigned int value) noexcept
{
    return detail::reduce<detail::reduce_kind::sum>(value);
}

asc_stl_lib_experimental_simt_fn inline float warp_reduce_min(float value) noexcept
{
    return detail::reduce<detail::reduce_kind::minimum>(value);
}

asc_stl_lib_experimental_simt_fn inline int warp_reduce_min(int value) noexcept
{
    return detail::reduce<detail::reduce_kind::minimum>(value);
}

asc_stl_lib_experimental_simt_fn inline unsigned int warp_reduce_min(unsigned int value) noexcept
{
    return detail::reduce<detail::reduce_kind::minimum>(value);
}

asc_stl_lib_experimental_simt_fn inline float warp_reduce_max(float value) noexcept
{
    return detail::reduce<detail::reduce_kind::maximum>(value);
}

asc_stl_lib_experimental_simt_fn inline int warp_reduce_max(int value) noexcept
{
    return detail::reduce<detail::reduce_kind::maximum>(value);
}

asc_stl_lib_experimental_simt_fn inline unsigned int warp_reduce_max(unsigned int value) noexcept
{
    return detail::reduce<detail::reduce_kind::maximum>(value);
}

#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_warp_collectives_h
