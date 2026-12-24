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

#ifndef asc_stl_lib_experimental_numeric_elementwise_h
#define asc_stl_lib_experimental_numeric_elementwise_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "arithmetic.h"
#include "../__detail/elements.h"
#include "../__simd_types/vector_mask.h"

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_value<T> add(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_add(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}
template <class T>
__aicore__ inline void add(asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(
        dst, x, y, [](T a, T b) __aicore__ { return detail::unchecked_arithmetic<detail::arithmetic_op::add>(a, b); });
}

template <class T>
__simd_callee__ inline vector_value<T> subtract(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_sub(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}
template <class T>
__aicore__ inline void subtract(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(
        dst, x, y, [](T a, T b) __aicore__ { return detail::unchecked_arithmetic<detail::arithmetic_op::sub>(a, b); });
}

template <class T>
__simd_callee__ inline vector_value<T> multiply(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_mul(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}
template <class T>
__aicore__ inline void multiply(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y,
        [](T a, T b) __aicore__ { return detail::unchecked_arithmetic<detail::arithmetic_op::multiply>(a, b); });
}

template <class T>
__simd_callee__ inline vector_value<T> divide(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_div(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}
template <class T>
__aicore__ inline void divide(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_binary(dst, x, y,
        [](T a, T b) __aicore__ { return detail::unchecked_arithmetic<detail::arithmetic_op::divide>(a, b); });
}

template <class T>
__simd_callee__ inline vector_value<T> negate(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_neg(result, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}
template <class T>
__aicore__ inline void negate(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept
{
    detail::map_unary(
        dst, x, [](T v) __aicore__ { return detail::unchecked_arithmetic<detail::arithmetic_op::sub>(T{0}, v); });
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_elementwise_h
