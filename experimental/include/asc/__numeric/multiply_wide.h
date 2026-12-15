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

#ifndef asc_stl_lib_experimental_numeric_multiply_wide_h
#define asc_stl_lib_experimental_numeric_multiply_wide_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__simd_types/vector_mask.h"
#include <asc/std/type_traits>

#if asc_stl_lib_experimental_registers
namespace asc {

template <class To, class T>
__simd_callee__ inline vector_value<To> multiply_wide(
    vector_value<T> x, vector_value<T> y, unsigned part, vector_mask active) noexcept
{
    static_assert(asc::std::is_same_v<T, asc::std::int32_t> || asc::std::is_same_v<T, asc::std::uint32_t>,
        "multiply_wide requires 32-bit integer inputs");
    static_assert(asc::std::is_integral_v<To> && sizeof(To) == 2 * sizeof(T) && asc::std::is_signed_v<T> == asc::std::is_signed_v<To>);
    if (part > 1) {
        return {};
    }
    detail::native_register_t<T> lower, upper, first, second;
    asc_mull(lower, upper, detail::register_access::get(x), detail::register_access::get(y),
        detail::register_access::get(active));
    asc_intlv(first, second, lower, upper);
    return detail::register_access::make<To>((detail::native_register_t<To>)(part == 0 ? first : second));
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_numeric_multiply_wide_h
