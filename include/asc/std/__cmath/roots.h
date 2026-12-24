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

#ifndef asc_stl_lib_guard_std_detail_cmath_roots_h
#define asc_stl_lib_guard_std_detail_cmath_roots_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/__detail/execution_space.h>
#include <asc/std/__floating_point/cast.h>
#include <asc/std/__cmath/backend.h>
#include <asc/std/__floating_point/storage.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_integral.h>

// Inline definition of the asc_stl_lib_detail_has_long_double() gate (the
// config does not provide it): long double is host-only — AI-core compilation
// does not support long double.
#if !defined(asc_stl_lib_detail_has_long_double)
#if !asc_stl_lib_detail_device_compilation() && !defined(asc_stl_lib_disable_long_double_support)
#define asc_stl_lib_detail_has_long_double() 1
#else
#define asc_stl_lib_detail_has_long_double() 0
#endif
#endif  // asc_stl_lib_detail_has_long_double

CANN_ASC_STL_BEGIN_NAMESPACE

// sqrt/cbrt, three-layer dispatch: the float primary name and suffix aliases
// route through the backend — pure SIMT TUs go to the simt_api scalar
// library (reachable from __aicore__), everything else uses the compiler
// builtins; double/long double primary names, the l-suffix alias, and
// integral promotion are host-only (double is forbidden on the vector cores,
// long double on device); extended floating point (half/bfloat16/fp8 family)
// transits through float precision and round-trips in its original format.
// Integral promotion goes through double precision, matching the
// ::std::sqrt(int) shape of libstdc++.

//! @brief Square root. Domain error for negative inputs (returns NaN);
//! +0/-0 keep their sign; +inf -> +inf.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sqrt(
    float value) noexcept
{
#if asc_stl_lib_detail_simt_compilation()
    // Avoid flushing a positive subnormal to zero. For x = m * 2^-149,
    // sqrt(x) = sqrt(2*m) * 2^-75 and 2*m is exactly representable.
    const unsigned bits = ::asc::std::__fp_get_storage(value);
    if (bits != 0U && bits < 0x00800000U) {
        return ::sqrtf(static_cast<float>(bits << 1U)) * 0x1p-75F;
    }
#endif
    return asc_stl_lib_detail_float_math_call(sqrtf, __builtin_sqrtf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sqrtf(
    float value) noexcept
{
    return ::asc::std::sqrt(value);
}

//! @brief Extended floating point (half/bfloat16/fp8 family) sqrt: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp sqrt(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::sqrt(::asc::std::__fp_cast<float>(value)));
}

//! @brief Cube root. Negative inputs return the negative root (the domain is
//! all reals); the sign is faithful.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float cbrt(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(cbrtf, __builtin_cbrtf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float cbrtf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(cbrtf, __builtin_cbrtf, (value));
}

//! @brief Extended floating point (half/bfloat16/fp8 family) cbrt: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp cbrt(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::cbrt(::asc::std::__fp_cast<float>(value)));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion goes through double
// precision (same shape as ::std::sqrt(int)).

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sqrt(double value) noexcept
{
    return __builtin_sqrt(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sqrt(long double value) noexcept
{
    return __builtin_sqrtl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sqrtl(long double value) noexcept
{
    return __builtin_sqrtl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sqrt(Tp value) noexcept
{
    return ::asc::std::sqrt(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cbrt(double value) noexcept
{
    return __builtin_cbrt(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double cbrt(long double value) noexcept
{
    return __builtin_cbrtl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double cbrtl(long double value) noexcept
{
    return __builtin_cbrtl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cbrt(Tp value) noexcept
{
    return ::asc::std::cbrt(static_cast<double>(value));
}

#endif  // !asc_stl_lib_detail_device_compilation()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_roots_h
