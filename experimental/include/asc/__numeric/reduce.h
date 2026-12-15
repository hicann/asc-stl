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

#ifndef asc_stl_lib_experimental_numeric_reduce_h
#define asc_stl_lib_experimental_numeric_reduce_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__simd_types/vector_mask.h"

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_value<T> reduce_sum(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_reduce_sum(result, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__simd_callee__ inline vector_value<T> reduce_min(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_reduce_min(result, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__simd_callee__ inline vector_value<T> reduce_max(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> result;
    asc_reduce_max(result, detail::register_access::get(input), detail::register_access::get(active));
    return detail::register_access::make<T>(result);
}

template <class T>
__simd_callee__ inline vector_value<T> reduce_mean(vector_value<T> input, vector_mask active) noexcept
{
    detail::native_register_t<T> ones, size, result;
    const auto mask = detail::register_access::get(active);
    asc_duplicate_scalar(ones, T{1}, mask);
    asc_reduce_sum(size, ones, mask);
    asc_div(result, detail::register_access::get(reduce_sum(input, active)), size,
        detail::register_access::get(first_n_mask<T>(1)));
    return detail::register_access::make<T>(result);
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_reduce_h
