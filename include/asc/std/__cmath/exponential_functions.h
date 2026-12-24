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

#ifndef asc_stl_lib_guard_std_detail_cmath_exponential_functions_h
#define asc_stl_lib_guard_std_detail_cmath_exponential_functions_h

#include <asc/__detail/assert.h>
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
#include <asc/std/__type_traits/is_arithmetic.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/promote.h>
#include <asc/std/__type_traits/is_constant_evaluated.h>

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

// Exponential/scaling family, three-layer dispatch: the primary float name
// and the suffix aliases route through the backend — pure SIMT TUs go to the
// simt_api scalar library (reachable from __aicore__, including the frexpf
// form with the pointer out-param; expf/exp2f flush subnormal inputs and
// outputs), everything else uses the compiler builtins; double/long
// double/integral promotion and the l-suffix alias are host-only (the vector
// cores have no double-precision arithmetic, and long double is forbidden on
// device); extended floating point transits through float precision and
// round-trips in its original format.

// Extended floating point set for the exponential family: half/bfloat16 only
// (the fp8 scalar conversion path is unavailable on this compiler, so
// exposing the overloads would advertise calls that fail to compile).
template <class Tp>
inline constexpr bool __expo_supported_extended_v = false;
#if asc_stl_lib_detail_has_half()
template <>
inline constexpr bool __expo_supported_extended_v<half> = true;
#endif
#if asc_stl_lib_detail_has_bfloat16()
template <>
inline constexpr bool __expo_supported_extended_v<bfloat16_t> = true;
#endif

//! @brief Natural exponential e^@p value.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float exp(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(expf, __builtin_expf, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float expf(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(expf, __builtin_expf, (value));
}

//! @brief Extended floating point (half/bfloat16) exp: transits through
//! float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp exp(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::exp(::asc::std::__fp_cast<float>(value)));
}

//! @brief 2 raised to the power @p value.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float exp2(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(exp2f, __builtin_exp2f, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float exp2f(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(exp2f, __builtin_exp2f, (value));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp exp2(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::exp2(::asc::std::__fp_cast<float>(value)));
}

//! @brief e^@p value - 1; preserves precision when @p value is close to 0.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float expm1(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(expm1f, __builtin_expm1f, (value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float expm1f(
    float value) noexcept
{
    return asc_stl_lib_detail_float_math_call(expm1f, __builtin_expm1f, (value));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp expm1(Tp value) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::expm1(::asc::std::__fp_cast<float>(value)));
}

//! @brief Decomposes into a mantissa ([0.5, 1) or 0) and a base-2 exponent
//! (delivered through the @p exponent out-param).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float frexp(
    float value, int* exponent) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(exponent != nullptr, "math function needs writable output storage");
#endif
    return asc_stl_lib_detail_float_math_call(frexpf, __builtin_frexpf, (value, exponent));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float frexpf(
    float value, int* exponent) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(exponent != nullptr, "math function needs writable output storage");
#endif
    return asc_stl_lib_detail_float_math_call(frexpf, __builtin_frexpf, (value, exponent));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp frexp(
    Tp value, int* exponent) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::frexp(::asc::std::__fp_cast<float>(value), exponent));
}

//! @brief @p value * 2^@p exponent (inverse of frexp).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float ldexp(
    float value, int exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(ldexpf, __builtin_ldexpf, (value, exponent));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float ldexpf(
    float value, int exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(ldexpf, __builtin_ldexpf, (value, exponent));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp ldexp(
    Tp value, int exponent) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::ldexp(::asc::std::__fp_cast<float>(value), exponent));
}

//! @brief Splits into integral and fractional parts (integral part delivered
//! through the @p integer_part out-param, with the same sign as @p value).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float modf(
    float value, float* integer_part) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(integer_part != nullptr, "math function needs writable output storage");
#endif
#if asc_stl_lib_detail_simt_compilation()
    // Split binary32 directly. The device runtime has no modff symbol.
    const auto bits = ::asc::std::__fp_get_storage(value);
    const auto magnitude = bits & 0x7fffffffU;
    const auto signed_zero = ::asc::std::__fp_from_storage<float>(bits & 0x80000000U);
    if (magnitude < 0x3f800000U) {
        *integer_part = signed_zero;
        return value;
    }
    if (magnitude >= 0x4b000000U) {
        *integer_part = value;
        return magnitude > 0x7f800000U ? value : signed_zero;
    }
    const unsigned exponent = magnitude >> 23;
    const unsigned fraction_mask = (1U << (150U - exponent)) - 1U;
    *integer_part = ::asc::std::__fp_from_storage<float>(bits & ~fraction_mask);
    return (bits & fraction_mask) == 0 ? signed_zero : value - *integer_part;
#else
    return __builtin_modff(value, integer_part);
#endif
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float modff(
    float value, float* integer_part) noexcept
{
    return ::asc::std::modf(value, integer_part);
}

//! @brief @p value * FLT_RADIX^@p exponent (FLT_RADIX = 2).
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float scalbn(
    float value, int exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(scalbnf, __builtin_scalbnf, (value, exponent));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float scalbnf(
    float value, int exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(scalbnf, __builtin_scalbnf, (value, exponent));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp scalbn(
    Tp value, int exponent) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::scalbn(::asc::std::__fp_cast<float>(value), exponent));
}

//! @brief Same as scalbn, with a long exponent.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float scalbln(
    float value, long exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(scalblnf, __builtin_scalblnf, (value, exponent));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float scalblnf(
    float value, long exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(scalblnf, __builtin_scalblnf, (value, exponent));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp scalbln(
    Tp value, long exponent) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::scalbln(::asc::std::__fp_cast<float>(value), exponent));
}

//! @brief @p base raised to the power @p exponent.
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float pow(
    float base, float exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(powf, __builtin_powf, (base, exponent));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr float powf(
    float base, float exponent) noexcept
{
    return asc_stl_lib_detail_float_math_call(powf, __builtin_powf, (base, exponent));
}

template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp pow(
    Tp base, Tp exponent) noexcept
{
    return ::asc::std::__fp_cast<Tp>(
        ::asc::std::pow(::asc::std::__fp_cast<float>(base), ::asc::std::__fp_cast<float>(exponent)));
}

#if !asc_stl_lib_detail_device_compilation()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and integral promotion. Integral promotion aligns with the <cmath>
// standard: integral arguments are promoted to double, computed and returned
// as double.

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double exp(double value) noexcept
{
    return __builtin_exp(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double exp(long double value) noexcept
{
    return __builtin_expl(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double expl(long double value) noexcept
{
    return __builtin_expl(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double exp(Tp value) noexcept
{
    return ::asc::std::exp(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double exp2(double value) noexcept
{
    return __builtin_exp2(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double exp2(long double value) noexcept
{
    return __builtin_exp2l(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double exp2l(long double value) noexcept
{
    return __builtin_exp2l(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double exp2(Tp value) noexcept
{
    return ::asc::std::exp2(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double expm1(double value) noexcept
{
    return __builtin_expm1(value);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double expm1(long double value) noexcept
{
    return __builtin_expm1l(value);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double expm1l(long double value) noexcept
{
    return __builtin_expm1l(value);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double expm1(Tp value) noexcept
{
    return ::asc::std::expm1(static_cast<double>(value));
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double frexp(double value, int* exponent) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(exponent != nullptr, "math function needs writable output storage");
#endif
    return __builtin_frexp(value, exponent);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double frexp(long double value, int* exponent) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(exponent != nullptr, "math function needs writable output storage");
#endif
    return __builtin_frexpl(value, exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double frexpl(long double value, int* exponent) noexcept
{
#if !asc_stl_lib_detail_device_compilation()
    asc_stl_lib_detail_assert(exponent != nullptr, "math function needs writable output storage");
#endif
    return __builtin_frexpl(value, exponent);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double frexp(Tp value, int* exponent) noexcept
{
    return ::asc::std::frexp(static_cast<double>(value), exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double ldexp(double value, int exponent) noexcept
{
    return __builtin_ldexp(value, exponent);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double ldexp(long double value, int exponent) noexcept
{
    return __builtin_ldexpl(value, exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double ldexpl(long double value, int exponent) noexcept
{
    return __builtin_ldexpl(value, exponent);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double ldexp(Tp value, int exponent) noexcept
{
    return ::asc::std::ldexp(static_cast<double>(value), exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double scalbn(double value, int exponent) noexcept
{
    return __builtin_scalbn(value, exponent);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double scalbn(long double value, int exponent) noexcept
{
    return __builtin_scalbnl(value, exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double scalbnl(long double value, int exponent) noexcept
{
    return __builtin_scalbnl(value, exponent);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double scalbn(Tp value, int exponent) noexcept
{
    return ::asc::std::scalbn(static_cast<double>(value), exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double scalbln(double value, long exponent) noexcept
{
    return __builtin_scalbln(value, exponent);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double scalbln(long double value, long exponent) noexcept
{
    return __builtin_scalblnl(value, exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double scalblnl(long double value, long exponent) noexcept
{
    return __builtin_scalblnl(value, exponent);
}
#endif  // asc_stl_lib_detail_has_long_double()

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double scalbln(Tp value, long exponent) noexcept
{
    return ::asc::std::scalbln(static_cast<double>(value), exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr double pow(double base, double exponent) noexcept
{
    return __builtin_pow(base, exponent);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double pow(long double base, long double exponent) noexcept
{
    return __builtin_powl(base, exponent);
}

asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr long double powl(long double base, long double exponent) noexcept
{
    return __builtin_powl(base, exponent);
}
#endif  // asc_stl_lib_detail_has_long_double()

//! @brief pow over two arithmetic operands of different types: both promote
//! to the common width first.
template <class Tp, class Up, ::asc::std::enable_if_t<is_arithmetic_v<Tp> && is_arithmetic_v<Up>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_API constexpr __promote_t<Tp, Up> pow(Tp base, Up exponent) noexcept
{
    using result_type = __promote_t<Tp, Up>;
    static_assert(!(is_same_v<Tp, result_type> && is_same_v<Up, result_type>));
    return ::asc::std::pow(static_cast<result_type>(base), static_cast<result_type>(exponent));
}

#endif  // !asc_stl_lib_detail_device_compilation()

//! @brief Constant-evaluation-safe scalbn (used by internal components such
//! as complex division): in constant contexts a square-and-multiply loop
//! covers the full unsigned magnitude of INT_MIN (a plain square-and-multiply
//! loop drops one base factor for every nonzero exponent — avoided here); at
//! runtime it dispatches back to scalbn (device hardware / host libm).
template <class Tp>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_cmath_runtime_constexpr Tp __constexpr_scalbn(
    Tp value, int exponent) noexcept
{
    if (::asc::std::is_constant_evaluated()) {
        if (value == Tp(0) || exponent == 0 || value != value)
            return value;
        const bool negative = exponent < 0;
        unsigned int magnitude =
            negative ? static_cast<unsigned int>(-(exponent + 1)) + 1U : static_cast<unsigned int>(exponent);
        // The delivered floating point formats (binary16/32/64, bfloat16)
        // all have radix 2, so use the literal directly and avoid a
        // dependency on the limits specialization in device TUs.
        Tp multiplier = negative ? Tp(1) / Tp(2) : Tp(2);
        while (magnitude != 0) {
            if ((magnitude & 1U) != 0U)
                value *= multiplier;
            magnitude >>= 1U;
            if (magnitude != 0)
                multiplier *= multiplier;
        }
        return value;
    }
    return ::asc::std::scalbn(value, exponent);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_exponential_functions_h
