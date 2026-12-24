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

#ifndef asc_stl_lib_guard_std_detail_cmath_trigonometric_functions_h
#define asc_stl_lib_guard_std_detail_cmath_trigonometric_functions_h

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
#include <asc/std/cstdint>  // NOLINT(build/include_what_you_use) kept for transitive visibility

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

// Trigonometric family, three-layer dispatch: the primary float name and the
// suffix aliases route through the backend — pure SIMT TUs go to the simt_api
// scalar library (reachable from __aicore__), everything else uses the
// compiler builtins; double/long double/integral promotion and the l-suffix
// alias are host-only (the vector cores have no double-precision arithmetic,
// and long double is forbidden on device); extended floating point transits
// through float precision and round-trips in its original format.

//! @brief Sine sin(@p value).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sin(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(sinf, __builtin_sinf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sinf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(sinf, __builtin_sinf, (value));
}

//! @brief Extended floating point (half/bfloat16/fp8 family) sin: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp sin(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::sin(::asc::std::__fp_cast<float>(value)));
}

//! @brief Cosine cos(@p value).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float cos(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(cosf, __builtin_cosf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float cosf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(cosf, __builtin_cosf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp cos(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::cos(::asc::std::__fp_cast<float>(value)));
}

//! @brief Tangent tan(@p value).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float tan(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(tanf, __builtin_tanf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float tanf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(tanf, __builtin_tanf, (value));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp tan(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::tan(::asc::std::__fp_cast<float>(value)));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion aligns with the <cmath>
// standard: integral arguments are promoted to double, computed and returned
// as double (asserted dual-context contract: double on host, float on
// device).

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sin(double value) noexcept
{
    return __builtin_sin(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sin(long double value) noexcept
{
    return __builtin_sinl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sinl(long double value) noexcept
{
    return __builtin_sinl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sin(Tp value) noexcept
{
    return ::asc::std::sin(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cos(double value) noexcept
{
    return __builtin_cos(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double cos(long double value) noexcept
{
    return __builtin_cosl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double cosl(long double value) noexcept
{
    return __builtin_cosl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cos(Tp value) noexcept
{
    return ::asc::std::cos(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double tan(double value) noexcept
{
    return __builtin_tan(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double tan(long double value) noexcept
{
    return __builtin_tanl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double tanl(long double value) noexcept
{
    return __builtin_tanl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double tan(Tp value) noexcept
{
    return ::asc::std::tan(static_cast<double>(value));
}

#endif  // !asc_stl_lib_detail_device_compilation()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_trigonometric_functions_h
