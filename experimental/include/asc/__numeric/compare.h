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

#ifndef asc_stl_lib_experimental_numeric_compare_h
#define asc_stl_lib_experimental_numeric_compare_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/elements.h"
#include "../__simd_types/vector_mask.h"

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_mask equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_eq(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void equal(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a == b; });
}

template <class T>
__simd_callee__ inline vector_mask not_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_ne(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void not_equal(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a != b; });
}

template <class T>
__simd_callee__ inline vector_mask less(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_lt(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void less(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a < b; });
}

template <class T>
__simd_callee__ inline vector_mask less_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_le(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void less_equal(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a <= b; });
}

template <class T>
__simd_callee__ inline vector_mask greater(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_gt(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void greater(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a > b; });
}

template <class T>
__simd_callee__ inline vector_mask greater_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    vector_bool result;
    asc_ge(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make_mask(result);
}
template <class T>
__aicore__ inline void greater_equal(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return a >= b; });
}

template <class T>
__aicore__ inline void logical_and(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return static_cast<bool>(a) && static_cast<bool>(b); });
}

template <class T>
__aicore__ inline void logical_or(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return static_cast<bool>(a) || static_cast<bool>(b); });
}

template <class T>
__aicore__ inline void logical_xor(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y, [](T a, T b) __aicore__ { return static_cast<bool>(a) != static_cast<bool>(b); });
}

template <class T>
__aicore__ inline void logical_not(asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> input, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_unary(dst, input, [](T a) __aicore__ { return !static_cast<bool>(a); });
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_compare_h
