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

#ifndef asc_stl_lib_experimental_bit_vector_bits_h
#define asc_stl_lib_experimental_bit_vector_bits_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "elements.h"
#include <asc/simd_types>

namespace asc {

#if asc_stl_lib_experimental_registers
namespace detail {
template <class T>
__aicore__ inline status check_shift_inputs(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y) noexcept
{
    if ASCEND_IS_AIC {
        return status(execution_errc::unsupported);
    }
    if (dst.size() != x.size() || x.size() != y.size()) {
        return status(execution_errc::invalid_argument);
    }
    for (asc::std::size_t i = 0; i < y.size(); ++i) {
        if (static_cast<asc::std::make_unsigned_t<T>>(y[i]) >= sizeof(T) * 8) {
            return status(execution_errc::invalid_argument);
        }
    }
    return {};
}
}  // namespace detail

template <class T>
__simd_callee__ inline vector_value<T> bit_and(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_and(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status bit_and(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    return detail::map_binary(dst, x, y, [](T lhs, T rhs) __aicore__ { return static_cast<T>(lhs & rhs); });
}

template <class T>
__simd_callee__ inline vector_value<T> bit_or(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_or(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status bit_or(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    return detail::map_binary(dst, x, y, [](T lhs, T rhs) __aicore__ { return static_cast<T>(lhs | rhs); });
}

template <class T>
__simd_callee__ inline vector_value<T> bit_xor(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_xor(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status bit_xor(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    return detail::map_binary(dst, x, y, [](T lhs, T rhs) __aicore__ { return static_cast<T>(lhs ^ rhs); });
}

template <class T>
__simd_callee__ inline vector_value<T> shift_left(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    using CountRegister = detail::native_register_t<asc::std::make_signed_t<T>>;
    // The intrinsic takes signed counts even for unsigned data lanes.
    const auto counts = (CountRegister)detail::register_access::get(y);
    asc_shiftleft(result, detail::register_access::get(x), counts, detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status shift_left(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    const auto checked = detail::check_shift_inputs(dst, x, y);
    if (!checked.success()) {
        return checked;
    }
    return detail::map_binary(dst, x, y, [](T lhs, T rhs) __aicore__ {
        using Word = asc::std::make_unsigned_t<T>;
        return asc::std::bit_cast<T>(static_cast<Word>(static_cast<asc::std::uint64_t>(static_cast<Word>(lhs)) << rhs));
    });
}

template <class T>
__simd_callee__ inline vector_value<T> shift_right(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    using CountRegister = detail::native_register_t<asc::std::make_signed_t<T>>;
    // The intrinsic takes signed counts even for unsigned data lanes.
    const auto counts = (CountRegister)detail::register_access::get(y);
    asc_shiftright(result, detail::register_access::get(x), counts, detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status shift_right(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    const auto checked = detail::check_shift_inputs(dst, x, y);
    if (!checked.success()) {
        return checked;
    }
    return detail::map_binary(dst, x, y, [](T lhs, T rhs) __aicore__ { return static_cast<T>(lhs >> rhs); });
}

template <class T>
__simd_callee__ inline vector_value<T> bit_not(vector_value<T> x, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_not(result, detail::register_access::get(x), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__aicore__ inline status bit_not(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    return detail::map_unary(dst, x, [](T value) __aicore__ { return static_cast<T>(~value); });
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_bit_vector_bits_h
