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

#ifndef asc_stl_lib_experimental_numeric_axis_reduce_h
#define asc_stl_lib_experimental_numeric_axis_reduce_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__mdspan/view_access.h"
#include "indexed_value.h"
#include "arithmetic.h"
#include "../__detail/status.h"
#include "../__detail/integer_range.h"
#include <asc/std/limits>

#if asc_stl_lib_experimental_registers
namespace asc {
namespace detail {

enum class reduction { sum, product, min, max, mean, all, any, argmin, argmax };

template <reduction Mode, class T>
__aicore__ indexed_value<T> initial_reduction() noexcept
{
    return {static_cast<T>(Mode == reduction::all || Mode == reduction::product), 0};
}

template <reduction Mode, class T>
__aicore__ void accumulate(indexed_value<T>& aggregate, T value, asc::std::size_t index) noexcept
{
    if constexpr (Mode == reduction::sum || Mode == reduction::mean) {
        aggregate.value = unchecked_arithmetic<arithmetic_op::add>(aggregate.value, value);
    } else if constexpr (Mode == reduction::product) {
        aggregate.value = unchecked_arithmetic<arithmetic_op::multiply>(aggregate.value, value);
    } else if constexpr (Mode == reduction::all) {
        aggregate.value = static_cast<T>(aggregate.value != 0 && value != 0);
    } else if constexpr (Mode == reduction::any) {
        aggregate.value = static_cast<T>(aggregate.value != 0 || value != 0);
    } else {
        constexpr bool minimum = Mode == reduction::min || Mode == reduction::argmin;
        if (index == 0 || (minimum ? value < aggregate.value : aggregate.value < value)) {
            aggregate = {value, index};
        }
    }
}

template <class T>
__aicore__ T divide_by_count(T sum, asc::std::size_t count) noexcept
{
    if constexpr (asc::std::is_integral_v<T>) {
        if constexpr (asc::std::is_signed_v<T>) {
            if (sum < 0) {
                // Avoid negating the minimum signed value. For count > 1 the quotient fits in T.
                if (count == 1) {
                    return sum;
                }
                const auto magnitude = asc::std::uint64_t{0} - static_cast<asc::std::uint64_t>(sum);
                return static_cast<T>(-static_cast<T>(magnitude / count));
            }
        }
        return static_cast<T>(static_cast<asc::std::uint64_t>(sum) / count);
    } else {
        return static_cast<T>(sum / static_cast<T>(count));
    }
}

template <reduction Mode, class T, class Output>
__aicore__ void write_reduction(
    Output& out, asc::std::size_t index, indexed_value<T> value, asc::std::size_t count) noexcept
{
    using Element = local_element_t<Output>;
    if constexpr (Mode == reduction::argmin || Mode == reduction::argmax) {
        if constexpr (asc::std::is_same_v<Element, indexed_value<T>>) {
            auto& element = rank_one_element(out, index);
            element.value = value.value;
            element.index = value.index;
        } else {
            rank_one_element(out, index) = static_cast<Element>(value.index);
        }
    } else {
        if constexpr (Mode == reduction::mean) {
            value.value = divide_by_count(value.value, count);
        }
        rank_one_element(out, index) = static_cast<Element>(value.value);
    }
}

template <reduction Mode, class T, class Output>
__aicore__ bool valid_reduction_length(asc::std::size_t count) noexcept
{
    if constexpr (Mode == reduction::argmin || Mode == reduction::argmax) {
        using Element = local_element_t<Output>;
        if constexpr (!asc::std::is_same_v<Element, indexed_value<T>>) {
            // Check the whole axis before writing even the first result.
            return count != 0 && representable<Element>(count - 1);
        }
    }
    return count != 0 || Mode == reduction::sum || Mode == reduction::product || Mode == reduction::all ||
        Mode == reduction::any;
}

template <reduction Mode, class T, class Input, class Output>
__aicore__ execution_status axis_reduction(Output dst, Input src, unsigned axis) noexcept
{
    if (axis >= view_rank<Input>) {
        return execution_status(execution_errc::invalid_argument);
    }
    if constexpr (view_rank<Output> != 1) {
        return execution_status(execution_errc::invalid_argument);
    } else if constexpr (view_rank<Input> == 1) {
        if (dst.size() != 1 || !valid_reduction_length<Mode, T, Output>(src.size())) {
            return execution_status(execution_errc::invalid_argument);
        }
        auto value = initial_reduction<Mode, T>();
        for (asc::std::size_t i = 0; i < src.size(); ++i) {
            accumulate<Mode>(value, static_cast<T>(rank_one_element(src, i)), i);
        }
        write_reduction<Mode>(dst, 0, value, src.size());
    } else if constexpr (view_rank<Input> == 2) {
        const auto count = static_cast<asc::std::size_t>(src.extent(axis));
        const auto length = static_cast<asc::std::size_t>(src.extent(1 - axis));
        if (dst.size() != length || (length != 0 && !valid_reduction_length<Mode, T, Output>(count))) {
            return execution_status(execution_errc::invalid_argument);
        }
        for (asc::std::size_t position = 0; position < length; ++position) {
            auto value = initial_reduction<Mode, T>();
            for (asc::std::size_t i = 0; i < count; ++i) {
                accumulate<Mode>(value, static_cast<T>(axis == 0 ? src(i, position) : src(position, i)), i);
            }
            write_reduction<Mode>(dst, position, value, count);
        }
    } else {
        return execution_status(execution_errc::unsupported);
    }
    return {};
}

}  // namespace detail

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_sum(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::sum, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_product(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::product, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_min(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::min, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_max(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::max, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_mean(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::mean, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_all(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::all, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status reduce_any(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::any, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status argmin(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::argmin, T>(dst, src, axis);
}

template <class T, class Input, class Output>
__aicore__ inline execution_status argmax(
    Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    return detail::axis_reduction<detail::reduction::argmax, T>(dst, src, axis);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_axis_reduce_h
