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

#ifndef asc_stl_lib_experimental_cmath_register_math_h
#define asc_stl_lib_experimental_cmath_register_math_h

#include <asc/__detail/compiler_config.h>

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__memory/vector_access.h"

#if asc_stl_lib_experimental_registers
namespace asc {

template <class T>
__simd_callee__ inline vector_value<T> abs(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_abs(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> sqrt(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_sqrt(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> exp(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_exp(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> log(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_ln(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> ceil(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_ceil(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> floor(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_floor(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> round(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_round(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> rint(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_rint(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> trunc(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> dst;
    asc_trunc(dst, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(dst);
}

template <class T>
__simd_callee__ inline vector_value<T> log2(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> value;
    asc_mul_scalar(value, detail::register_access::get(log(input, active)),
        static_cast<detail::register_element_t<T>>(1.4426950408889634f), detail::register_access::get(active));
    return detail::register_access::make<T>(value);
}

template <class T>
__simd_callee__ inline vector_value<T> log10(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> value;
    asc_mul_scalar(value, detail::register_access::get(log(input, active)),
        static_cast<detail::register_element_t<T>>(0.4342944819032518f), detail::register_access::get(active));
    return detail::register_access::make<T>(value);
}

template <class T>
__simd_callee__ inline vector_value<T> fma(
    vector_value<T> x, vector_value<T> y, vector_value<T> z, vector_mask active) noexcept
{
    auto result = detail::register_access::get(z);
    asc_fma(
        result, detail::register_access::get(x), detail::register_access::get(y), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_cmath_register_math_h
