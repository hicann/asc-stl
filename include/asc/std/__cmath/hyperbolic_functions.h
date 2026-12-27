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

#ifndef asc_stl_lib_guard_std_detail_cmath_hyperbolic_functions_h
#define asc_stl_lib_guard_std_detail_cmath_hyperbolic_functions_h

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
#include <asc/std/__floating_point/storage.h>
#include <asc/std/__cmath/backend.h>
#include <asc/std/__cmath/isinf.h>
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

// Hyperbolic family, three-layer dispatch: the primary float name and the
// suffix aliases route through the backend — pure SIMT TUs go to the simt_api
// scalar library (reachable from __aicore__), everything else uses the
// compiler builtins; double/long double/integral promotion and the l-suffix
// alias are host-only (the vector cores have no double-precision arithmetic,
// and long double is forbidden on device); extended floating point transits
// through float precision and round-trips in its original format.

//! @brief Hyperbolic sine sinh(@p value) = (e^x - e^-x) / 2.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sinh(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(sinhf, __builtin_sinhf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float sinhf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(sinhf, __builtin_sinhf, (value));
}

//! @brief Extended floating point (half/bfloat16/fp8 family) sinh: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp sinh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::sinh(::asc::std::__fp_cast<float>(value)));
}

//! @brief Hyperbolic cosine cosh(@p value) = (e^x + e^-x) / 2.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float cosh(
    float value) noexcept
{
#if asc_stl_lib_detail_simt_compilation()
    if (::asc::std::isinf(value)) {
        return __builtin_huge_valf();
    }
#endif
    return asc_stl_lib_detail_float_math_call(coshf, __builtin_coshf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float coshf(
    float value) noexcept
{
    return ::asc::std::cosh(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp cosh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::cosh(::asc::std::__fp_cast<float>(value)));
}

//! @brief Hyperbolic tangent tanh(@p value) = sinh(x) / cosh(x).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float tanh(
    float value) noexcept
{
#if asc_stl_lib_detail_simt_compilation()
    const auto bits = ::asc::std::__fp_get_storage(value);
    const auto magnitude = bits & 0x7fffffffU;
    // |x - tanh(x)| <= |x|^3 / 3. Up to 2^-12 this rounds back to x in binary32.
    // Test the representation before any arithmetic can flush a subnormal or lose -0.
    if (magnitude <= 0x39800000U) {
        return value;
    }
    if (magnitude < 0x3e800000U) {
        // The native expression subtracts nearly equal terms near zero. On |x| < 1/4
        // use the odd Taylor series through x^11 instead.
        const float square = value * value;
        float p = -1382.0F / 155925.0F;
        p = 62.0F / 2835.0F + square * p;
        p = -17.0F / 315.0F + square * p;
        p = 2.0F / 15.0F + square * p;
        p = -1.0F / 3.0F + square * p;
        return value + (value * square) * p;
    }
    // Use the same native evaluation for both signs to preserve odd symmetry.
    const float result = ::tanhf(::asc::std::__fp_from_storage<float>(magnitude));
    return (bits & 0x80000000U) != 0 ? -result : result;
#else
    return asc_stl_lib_detail_float_math_call(tanhf, __builtin_tanhf, (value));
#endif
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float tanhf(
    float value) noexcept
{
    return ::asc::std::tanh(value);
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp tanh(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::tanh(::asc::std::__fp_cast<float>(value)));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion aligns with the <cmath>
// standard: integral arguments are promoted to double, computed and returned
// as double.

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sinh(double value) noexcept
{
    return __builtin_sinh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sinh(long double value) noexcept
{
    return __builtin_sinhl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double sinhl(long double value) noexcept
{
    return __builtin_sinhl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double sinh(Tp value) noexcept
{
    return ::asc::std::sinh(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cosh(double value) noexcept
{
    return __builtin_cosh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double cosh(long double value) noexcept
{
    return __builtin_coshl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double coshl(long double value) noexcept
{
    return __builtin_coshl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double cosh(Tp value) noexcept
{
    return ::asc::std::cosh(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double tanh(double value) noexcept
{
    return __builtin_tanh(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double tanh(long double value) noexcept
{
    return __builtin_tanhl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double tanhl(long double value) noexcept
{
    return __builtin_tanhl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double tanh(Tp value) noexcept
{
    return ::asc::std::tanh(static_cast<double>(value));
}

#endif  // !asc_stl_lib_detail_device_compilation()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_hyperbolic_functions_h
