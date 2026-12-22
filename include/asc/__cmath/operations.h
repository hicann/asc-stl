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

#ifndef asc_stl_lib_guard_detail_cmath_operations_h
#define asc_stl_lib_guard_detail_cmath_operations_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

namespace asc::detail {

// Extension math backend vocabulary.  Status: the public <asc/cmath> facade
// implements its own integer/sincos vocabulary and currently consumes none of
// these classification primitives; they stay delivered because the semantics
// suite (test/support/b024_semantics.h) pins their behaviour, and they remain
// the designated primitives should the facade delegate to them.  Removing the
// file or wiring the facade onto it is a product decision.  The
// classification and sign primitives are expressed through compiler builtins
// so Host, D-SIMD and D-SIMT share one spelling.  The delivered float math
// itself is owned by the standard __cmath backend.
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
CANN_ASC_STL_API constexpr bool math_is_nan(float value) noexcept
#else
CANN_ASC_STL_API bool math_is_nan(float value) noexcept
#endif
{
    return __builtin_isnan(value);
}

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
CANN_ASC_STL_API constexpr bool math_is_inf(float value) noexcept
#else
CANN_ASC_STL_API bool math_is_inf(float value) noexcept
#endif
{
    return __builtin_isinf(value);
}

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
CANN_ASC_STL_API constexpr bool math_sign_bit(float value) noexcept
#else
CANN_ASC_STL_API bool math_sign_bit(float value) noexcept
#endif
{
    return __builtin_signbit(value);
}

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
CANN_ASC_STL_API constexpr float math_quiet_nan() noexcept
#else
CANN_ASC_STL_API float math_quiet_nan() noexcept
#endif
{
    return __builtin_nanf("");
}

CANN_ASC_STL_API constexpr float math_infinity() noexcept
{
    return __builtin_huge_valf();
}

// Truncation towards zero (NOT half-away-from-zero rounding: 2.5 gives 2,
// not 3) that preserves the sign of a zero input, so the standard signed-zero
// contract survives backend dispatch.  Callers wanting std::round semantics
// must not route through this primitive.
CANN_ASC_STL_API constexpr float math_round_preserve_zero(float value) noexcept
{
    if (value == 0.0f || math_is_nan(value) || math_is_inf(value)) {
        return value;
    }
    return value > 0.0f ? __builtin_floorf(value) : -__builtin_floorf(-value);
}

}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_cmath_operations_h
