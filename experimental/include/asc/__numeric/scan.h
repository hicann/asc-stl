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

#ifndef asc_stl_lib_experimental_numeric_scan_h
#define asc_stl_lib_experimental_numeric_scan_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__mdspan/view_access.h"
#include "arithmetic.h"
#include "../__detail/status.h"

#if asc_stl_lib_experimental_registers
namespace asc {

template <class Output, class Input>
__aicore__ inline execution_status inclusive_scan(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    using T = detail::local_element_t<Output>;
    if constexpr (detail::view_rank<Input> != detail::view_rank<Output>) {
        return execution_status(execution_errc::invalid_argument);
    } else if constexpr (detail::view_rank<Input> == 1) {
        if (axis != 0 || src.size() != dst.size()) {
            return execution_status(execution_errc::invalid_argument);
        }
        T sum{};
        for (asc::std::size_t i = 0; i < src.size(); ++i) {
            sum = detail::unchecked_arithmetic<detail::arithmetic_op::add>(
                sum, static_cast<T>(detail::rank_one_element(src, i)));
            detail::rank_one_element(dst, i) = sum;
        }
    } else if constexpr (detail::view_rank<Input> == 2) {
        if (axis > 1 || dst.extent(0) != src.extent(0) || dst.extent(1) != src.extent(1)) {
            return execution_status(execution_errc::invalid_argument);
        }
        const auto count = static_cast<asc::std::size_t>(src.extent(axis));
        const auto length = static_cast<asc::std::size_t>(src.extent(1 - axis));
        for (asc::std::size_t line = 0; line < length; ++line) {
            T sum{};
            for (asc::std::size_t i = 0; i < count; ++i) {
                const auto row = axis == 0 ? i : line;
                const auto col = axis == 0 ? line : i;
                sum = detail::unchecked_arithmetic<detail::arithmetic_op::add>(sum, static_cast<T>(src(row, col)));
                dst(row, col) = sum;
            }
        }
    } else {
        return execution_status(execution_errc::unsupported);
    }
    return {};
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_scan_h
