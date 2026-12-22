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

#ifndef asc_stl_lib_guard_std_detail_bit_rotate_h
#define asc_stl_lib_guard_std_detail_bit_rotate_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__limits/numeric_limits.h>
#include <asc/std/__type_traits/is_unsigned_integer.h>
#include <asc/std/cstdint>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class _Tp>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr __unsigned_integer_result_t<_Tp, _Tp> rotl(
    const _Tp value, const int count) noexcept
{
    // NOLINTNEXTLINE(build/include_what_you_use)
    const int digits = numeric_limits<_Tp>::digits;
    int effective = count % digits;
    if (effective < 0) {
        effective += digits;
    }
    if (effective == 0) {
        return value;
    }
    return static_cast<_Tp>((value << effective) | (value >> (digits - effective)));
}

template <class _Tp>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr __unsigned_integer_result_t<_Tp, _Tp> rotr(
    const _Tp value, const int count) noexcept
{
    // NOLINTNEXTLINE(build/include_what_you_use)
    const int digits = numeric_limits<_Tp>::digits;
    int effective = count % digits;
    if (effective < 0) {
        effective += digits;
    }
    if (effective == 0) {
        return value;
    }
    return static_cast<_Tp>((value >> effective) | (value << (digits - effective)));
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_bit_rotate_h
