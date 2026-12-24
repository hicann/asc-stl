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

#ifndef asc_stl_lib_guard_std_detail_cmath_inverse_hyperbolic_functions_h
#define asc_stl_lib_guard_std_detail_cmath_inverse_hyperbolic_functions_h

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

// Inverse hyperbolic family, three-layer dispatch: the primary float name
// and the suffix aliases route through the backend — pure SIMT TUs go to the
// simt_api scalar library (reachable from __aicore__; the device-side
// asinhf input domain is [-65504, 65504]), everything else uses the compiler
// builtins; double/long double/integral promotion and the l-suffix alias are
// host-only (the vector cores have no double-precision arithmetic, and long
// double is forbidden on device); extended floating point transits through
// float precision and round-trips in its original format.

//! @brief Inverse hyperbolic cosine, domain [1, +inf), range [0, +inf).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float acosh(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(acoshf, __builtin_acoshf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float acoshf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(acoshf, __builtin_acoshf, (value));
}

//! @brief Extended floating point (half/bfloat16/fp8 family) acosh: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp acosh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::acosh(::asc::std::__fp_cast<float>(value)));
}

//! @brief Inverse hyperbolic sine, domain (-inf, +inf), range (-inf, +inf).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float asinh(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(asinhf, __builtin_asinhf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float asinhf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(asinhf, __builtin_asinhf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp asinh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::asinh(::asc::std::__fp_cast<float>(value)));
}

//! @brief Inverse hyperbolic tangent, domain (-1, 1), range (-inf, +inf).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float atanh(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(atanhf, __builtin_atanhf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float atanhf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(atanhf, __builtin_atanhf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp atanh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::atanh(::asc::std::__fp_cast<float>(value)));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion aligns with the <cmath>
// standard: integral arguments are promoted to double, computed and returned
// as double.

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double acosh(double value) noexcept
{
    return __builtin_acosh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double acosh(long double value) noexcept
{
    return __builtin_acoshl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double acoshl(long double value) noexcept
{
    return __builtin_acoshl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double acosh(Tp value) noexcept
{
    return ::asc::std::acosh(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double asinh(double value) noexcept
{
    return __builtin_asinh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double asinh(long double value) noexcept
{
    return __builtin_asinhl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double asinhl(long double value) noexcept
{
    return __builtin_asinhl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double asinh(Tp value) noexcept
{
    return ::asc::std::asinh(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double atanh(double value) noexcept
{
    return __builtin_atanh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double atanh(long double value) noexcept
{
    return __builtin_atanhl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double atanhl(long double value) noexcept
{
    return __builtin_atanhl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double atanh(Tp value) noexcept
{
    return ::asc::std::atanh(static_cast<double>(value));
}

#endif  // !asc_stl_lib_detail_device_compilation()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_inverse_hyperbolic_functions_h
