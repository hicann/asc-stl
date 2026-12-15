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

#ifndef asc_stl_lib_experimental_numeric_carry_h
#define asc_stl_lib_experimental_numeric_carry_h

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

namespace asc {
#if asc_stl_lib_experimental_registers

template <class T>
__simd_callee__ inline vector_value<T> add_carry(
    vector_value<T> a, vector_value<T> b, vector_mask input, vector_mask& output, vector_mask active) noexcept
{
    static_assert(asc::std::is_same_v<T, asc::std::uint32_t>);
    vector_bool carry;
    detail::native_register_t<T> result;
    asc_addc(carry, result, detail::register_access::get(a), detail::register_access::get(b),
        detail::register_access::get(input), detail::register_access::get(active));
    output = detail::register_access::make_mask(carry);
    return detail::register_access::make<T>(result);
}

template <class T>
__simd_callee__ inline vector_value<T> sub_borrow(
    vector_value<T> a, vector_value<T> b, vector_mask no_borrow_in, vector_mask& no_borrow_out, vector_mask active) noexcept
{
    static_assert(asc::std::is_same_v<T, asc::std::uint32_t>);
    vector_bool carry;
    detail::native_register_t<T> result;
    asc_subc(carry, result, detail::register_access::get(a), detail::register_access::get(b),
        detail::register_access::get(no_borrow_in), detail::register_access::get(active));
    no_borrow_out = detail::register_access::make_mask(carry);
    return detail::register_access::make<T>(result);
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_carry_h
