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

#ifndef asc_stl_lib_experimental_numeric_statistics_h
#define asc_stl_lib_experimental_numeric_statistics_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/cstdint>
#include <asc/std/span>
#include "../__detail/config.h"
#include "arithmetic.h"
#include "../__detail/status.h"
#include "../__detail/checked_size.h"

#if asc_stl_lib_experimental_registers
namespace asc {

template <class T, class Count = asc::std::uint32_t>
__aicore__ inline execution_status histogram(asc::std::span<asc_stl_lib_simt_ubuf Count> counts,
    asc::std::span<asc_stl_lib_simt_ubuf const T> values, asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept
{
    if (edges.size() < 2 || counts.size() != edges.size() - 1 ||
        values.size() > static_cast<asc::std::size_t>((asc::std::numeric_limits<Count>::max)())) {
        return execution_status(execution_errc::invalid_argument);
    }
    for (asc::std::size_t i = 1; i < edges.size(); ++i) {
        if (!(edges[i - 1] < edges[i])) {
            return execution_status(execution_errc::invalid_argument);
        }
    }
    for (asc::std::size_t i = 0; i < counts.size(); ++i) {
        counts[i] = Count{};
    }
    for (asc::std::size_t i = 0; i < values.size(); ++i) {
        const auto value = values[i];
        if (!(value >= edges[0] && value < edges[edges.size() - 1])) {
            continue;
        }
        asc::std::size_t low = 0, high = counts.size();
        while (high - low > 1) {
            const auto middle = low + (high - low) / 2;
            if (value < edges[middle]) {
                high = middle;
            } else {
                low = middle;
            }
        }
        ++counts[low];
    }
    return {};
}

template <class T, class Count = asc::std::uint32_t>
__aicore__ inline execution_status cumulative_histogram(asc::std::span<asc_stl_lib_simt_ubuf Count> counts,
    asc::std::span<asc_stl_lib_simt_ubuf const T> values, asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept
{
    const auto state = histogram(counts, values, edges);
    if (state.success()) {
        for (asc::std::size_t i = 1; i < counts.size(); ++i) {
            counts[i] += counts[i - 1];
        }
    }
    return state;
}

template <class T>
__aicore__ inline execution_status reduce_xor_sum(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    if (dst.size() != 1 || x.size() != y.size()) {
        return execution_status(execution_errc::invalid_argument);
    }
    T value{};
    for (asc::std::size_t i = 0; i < x.size(); ++i) {
        value = detail::unchecked_arithmetic<detail::arithmetic_op::add>(value, static_cast<T>(x[i] ^ y[i]));
    }
    dst[0] = value;
    return {};
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_statistics_h
