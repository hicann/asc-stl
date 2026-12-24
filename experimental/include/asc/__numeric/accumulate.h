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

#ifndef asc_stl_lib_experimental_numeric_accumulate_h
#define asc_stl_lib_experimental_numeric_accumulate_h

#include <asc/__detail/precondition.h>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "elementwise.h"

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_value<T> multiply_add(
    vector_value<T> a, vector_value<T> b, vector_value<T> c, vector_mask active) noexcept
{
    return add(multiply(a, b, active), c, active);
}
template <class T>
__aicore__ inline void multiply_add(asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> a, asc::std::span<asc_stl_lib_simt_ubuf const T> b) noexcept
{
    if ASCEND_IS_AIC {
        asc_stl_lib_detail_precondition(false, "elementwise operation requires AIV");
        return;
    }
    asc_stl_lib_detail_precondition(
        !(dst.size() != a.size() || dst.size() != b.size()), "multiply_add requires compatible lengths");
    for (asc::std::size_t i = 0; i < dst.size(); ++i) {
        const auto product = detail::unchecked_arithmetic<detail::arithmetic_op::multiply>(a[i], b[i]);
        dst[i] = detail::unchecked_arithmetic<detail::arithmetic_op::add>(dst[i], product);
    }
}

template <class T>
__simd_callee__ inline vector_value<T> scaled_add(
    vector_value<T> dst, vector_value<T> x, T factor, vector_mask active) noexcept
{
    detail::native_register_t<T> scaled;
    asc_mul_scalar(scaled, detail::register_access::get(x), factor, detail::register_access::get(active));
    return add(dst, detail::register_access::make<T>(scaled), active);
}
template <class T>
__aicore__ inline void scaled_add(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, T factor) noexcept
{
    if ASCEND_IS_AIC {
        asc_stl_lib_detail_precondition(false, "elementwise operation requires AIV");
        return;
    }
    asc_stl_lib_detail_precondition(!(dst.size() != x.size()), "scaled_add requires compatible lengths");
    for (asc::std::size_t i = 0; i < dst.size(); ++i) {
        const auto scaled = detail::unchecked_arithmetic<detail::arithmetic_op::multiply>(x[i], factor);
        dst[i] = detail::unchecked_arithmetic<detail::arithmetic_op::add>(dst[i], scaled);
    }
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_accumulate_h
