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

#ifndef asc_stl_lib_guard_std_detail_cmath_rounding_functions_h
#define asc_stl_lib_guard_std_detail_cmath_rounding_functions_h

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
#include <asc/std/__cmath/copysign.h>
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

// Rounding/nearest-integer family, three-layer dispatch: the primary float
// name and the suffix aliases route through the backend — pure SIMT TUs go to
// the simt_api scalar library (reachable from __aicore__), everything else
// uses the compiler builtins; double/long double/integral promotion and the
// l-suffix alias are host-only (the vector cores have no double-precision
// arithmetic, and long double is forbidden on device); extended floating
// point (half/bfloat16/fp8 family) transits through float precision. Floating
// rounding returns the input format; lrint/lround and llrint/llround retain
// their long and long-long integer result types.

// SIMT rounding can return +0 for negative fractions. Keep the backend's
// rounding decision and restore the input sign only for a zero result.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API constexpr float __restore_rounded_zero(
    float value, float rounded) noexcept
{
#if asc_stl_lib_detail_simt_compilation()
    return rounded == 0.0F ? ::asc::std::copysign(rounded, value) : rounded;
#else
    (void)value;
    return rounded;
#endif
}

//! @brief Smallest integer value not less than @p value. Zero returns
//! directly with its sign preserved (-0.0 -> -0.0).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float ceil(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    const float rounded = asc_stl_lib_detail_float_math_call(ceilf, __builtin_ceilf, (value));
    return ::asc::std::__restore_rounded_zero(value, rounded);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float ceilf(
    float value) noexcept
{
    return ::asc::std::ceil(value);
}

//! @brief Extended floating point (half/bfloat16/fp8 family) ceil: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp ceil(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::ceil(::asc::std::__fp_cast<float>(value)));
}

//! @brief Largest integer value not greater than @p value. Zero returns
//! directly with its sign preserved (-0.0 -> -0.0).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float floor(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    return asc_stl_lib_detail_float_math_call(floorf, __builtin_floorf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float floorf(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    return asc_stl_lib_detail_float_math_call(floorf, __builtin_floorf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp floor(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::floor(::asc::std::__fp_cast<float>(value)));
}

//! @brief Rounds toward zero. Zero returns directly with its sign preserved
//! (-0.0 -> -0.0).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float trunc(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    const float rounded = asc_stl_lib_detail_float_math_call(truncf, __builtin_truncf, (value));
    return ::asc::std::__restore_rounded_zero(value, rounded);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float truncf(
    float value) noexcept
{
    return ::asc::std::trunc(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp trunc(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::trunc(::asc::std::__fp_cast<float>(value)));
}

//! @brief Rounds to nearest, halfway cases away from zero (round(2.5) = 3,
//! round(-2.5) = -3).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float round(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    const float rounded = asc_stl_lib_detail_float_math_call(roundf, __builtin_roundf, (value));
    return ::asc::std::__restore_rounded_zero(value, rounded);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float roundf(
    float value) noexcept
{
    return ::asc::std::round(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp round(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::round(::asc::std::__fp_cast<float>(value)));
}

//! @brief Rounds to nearest according to the current rounding mode (even by
//! default).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float rint(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    const float rounded = asc_stl_lib_detail_float_math_call(rintf, __builtin_rintf, (value));
    return ::asc::std::__restore_rounded_zero(value, rounded);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float rintf(
    float value) noexcept
{
    return ::asc::std::rint(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp rint(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::rint(::asc::std::__fp_cast<float>(value)));
}

//! @brief Rounds to nearest (same as rint) but does not raise the inexact
//! floating-point exception.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float nearbyint(
    float value) noexcept
{
    if (value == 0.0F)
        return value;
    const float rounded = asc_stl_lib_detail_float_math_call(nearbyintf, __builtin_nearbyintf, (value));
    return ::asc::std::__restore_rounded_zero(value, rounded);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float nearbyintf(
    float value) noexcept
{
    return ::asc::std::nearbyint(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp nearbyint(
    Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::nearbyint(::asc::std::__fp_cast<float>(value)));
}

//! @brief Rounds according to the current rounding mode and converts to
//! long.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lrint(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(lrintf, __builtin_lrintf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lrintf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(lrintf, __builtin_lrintf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lrint(
    Tp value) noexcept
{
    return ::asc::std::lrint(::asc::std::__fp_cast<float>(value));
}

//! @brief Rounds to nearest (halfway cases away from zero) and converts to
//! long.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lround(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(lroundf, __builtin_lroundf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lroundf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(lroundf, __builtin_lroundf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long lround(
    Tp value) noexcept
{
    return ::asc::std::lround(::asc::std::__fp_cast<float>(value));
}

//! @brief Rounds according to the current rounding mode and converts to
//! long long.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llrint(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(llrintf, __builtin_llrintf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llrintf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(llrintf, __builtin_llrintf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llrint(
    Tp value) noexcept
{
    return ::asc::std::llrint(::asc::std::__fp_cast<float>(value));
}

//! @brief Rounds to nearest (halfway cases away from zero) and converts to
//! long long.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llround(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(llroundf, __builtin_llroundf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llroundf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(llroundf, __builtin_llroundf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr long long llround(
    Tp value) noexcept
{
    return ::asc::std::llround(::asc::std::__fp_cast<float>(value));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion aligns with the <cmath>
// standard: integral arguments are promoted to double, computed and returned
// as double.

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double ceil(double value) noexcept
{
    return __builtin_ceil(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double ceil(long double value) noexcept
{
    return __builtin_ceill(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double ceill(long double value) noexcept
{
    return __builtin_ceill(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double ceil(Tp value) noexcept
{
    return ::asc::std::ceil(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double floor(double value) noexcept
{
    return __builtin_floor(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double floor(long double value) noexcept
{
    return __builtin_floorl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double floorl(long double value) noexcept
{
    return __builtin_floorl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double floor(Tp value) noexcept
{
    return ::asc::std::floor(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double trunc(double value) noexcept
{
    return __builtin_trunc(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double trunc(long double value) noexcept
{
    return __builtin_truncl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double truncl(long double value) noexcept
{
    return __builtin_truncl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double trunc(Tp value) noexcept
{
    return ::asc::std::trunc(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double round(double value) noexcept
{
    return __builtin_round(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double round(long double value) noexcept
{
    return __builtin_roundl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double roundl(long double value) noexcept
{
    return __builtin_roundl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double round(Tp value) noexcept
{
    return ::asc::std::round(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double rint(double value) noexcept
{
    return __builtin_rint(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double rint(long double value) noexcept
{
    return __builtin_rintl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double rintl(long double value) noexcept
{
    return __builtin_rintl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double rint(Tp value) noexcept
{
    return ::asc::std::rint(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double nearbyint(double value) noexcept
{
    return __builtin_nearbyint(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double nearbyint(long double value) noexcept
{
    return __builtin_nearbyintl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double nearbyintl(long double value) noexcept
{
    return __builtin_nearbyintl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double nearbyint(Tp value) noexcept
{
    return ::asc::std::nearbyint(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lrint(double value) noexcept
{
    return __builtin_lrint(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lrint(long double value) noexcept
{
    return __builtin_lrintl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lrintl(long double value) noexcept
{
    return __builtin_lrintl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lrint(Tp value) noexcept
{
    return ::asc::std::lrint(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lround(double value) noexcept
{
    return __builtin_lround(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lround(long double value) noexcept
{
    return __builtin_lroundl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lroundl(long double value) noexcept
{
    return __builtin_lroundl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long lround(Tp value) noexcept
{
    return ::asc::std::lround(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llrint(double value) noexcept
{
    return __builtin_llrint(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llrint(long double value) noexcept
{
    return __builtin_llrintl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llrintl(long double value) noexcept
{
    return __builtin_llrintl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llrint(Tp value) noexcept
{
    return ::asc::std::llrint(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llround(double value) noexcept
{
    return __builtin_llround(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llround(long double value) noexcept
{
    return __builtin_llroundl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llroundl(long double value) noexcept
{
    return __builtin_llroundl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long long llround(Tp value) noexcept
{
    return ::asc::std::llround(static_cast<double>(value));
}

// nexttoward: simt_api has no counterpart (absent from the SIMT API
// documentation), so it is host-only; the second parameter is long double
// per the C99 contract.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr float nexttoward(float value, long double toward) noexcept
{
    return __builtin_nexttowardf(value, toward);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr float nexttowardf(float value, long double toward) noexcept
{
    return __builtin_nexttowardf(value, toward);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double nexttoward(double value, long double toward) noexcept
{
    return __builtin_nexttoward(value, toward);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double nexttoward(
    long double value, long double toward) noexcept
{
    return __builtin_nexttowardl(value, toward);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double nexttowardl(
    long double value, long double toward) noexcept
{
    return __builtin_nexttowardl(value, toward);
}
#endif  // asc_stl_lib_detail_has_long_double()

#endif  // !asc_stl_lib_detail_device_compilation()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_rounding_functions_h
