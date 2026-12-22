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

#ifndef asc_stl_lib_guard_std_detail_cmath_hypot_h
#define asc_stl_lib_guard_std_detail_cmath_hypot_h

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
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_arithmetic.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/promote.h>

// Inline definition of the CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE() gate (the
// config does not provide it): long double is host-only — AI-core compilation
// does not support long double.
#if !defined(CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE)
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && !defined(ASC_DISABLE_LONG_DOUBLE_SUPPORT)
#define CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE() 1
#else
#define CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE() 0
#endif
#endif  // CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE

CANN_ASC_STL_BEGIN_NAMESPACE

// hypot, three-layer dispatch: the float primary name and suffix aliases
// route through the backend — pure SIMT TUs go to the simt_api scalar
// library (reachable from __aicore__), everything else uses the compiler
// builtins; double/long double primary names, the l-suffix alias, and
// mixed-type promote are host-only (double is forbidden on the vector cores,
// long double on device); extended floating point (half/bfloat16/fp8 family)
// transits through float precision and round-trips in its original format.
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
// Compare the exact sum of squares with the binary32 overflow midpoint.
// The magnitudes are sorted, finite, and the leading exponent is 127.
CANN_ASC_STL_HOST_SIMT_API bool __hypot_overflows(unsigned hi, unsigned mid, unsigned lo) noexcept
{
    constexpr unsigned long long midpoint = (1ULL << 25U) - 1ULL;
    constexpr unsigned leading_exp = 254U;
    const unsigned mid_exp = mid >> 23U;
    if (mid_exp < 242U) {
        return false;  // Two sides below 2^115 cannot bridge even the gap above FLT_MAX.
    }
    const unsigned long long a = ((hi & 0x7fffffU) | 0x800000U) << 1U;
    const unsigned long long b = ((mid & 0x7fffffU) | 0x800000U) << 1U;
    const unsigned long long c = ((lo & 0x7fffffU) | 0x800000U) << 1U;
    // In units of 2^103, the largest side and midpoint are integers.
    // Move the gap into the middle side's units only if two such squares
    // can reach it. This bounds the shifted gap to 51 bits.
    const unsigned long long gap = midpoint * midpoint - a * a;
    const unsigned shift = 2U * (leading_exp - mid_exp);
    if (gap > ((2ULL * b * b) >> shift)) {
        return false;
    }
    const unsigned delta = 2U * (mid_exp - (lo >> 23U));
    // Only the smallest square can be fractional in these units.
    const unsigned long long tail = delta >= 50U ? 0ULL : (c * c) >> delta;
    return b * b + tail >= (gap << shift);
}
#endif

//! @brief Overflow-free implementation of sqrt(x*x + y*y) (internal scaling;
//! the NaN/infinity contract is carried by native hypotf).
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR float hypot(
    float x, float y) noexcept
{
    const float result = CANN_ASC_STL_DETAIL_FLOAT_MATH_CALL(hypotf, __builtin_hypotf, (x, y));
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
    const unsigned ax = ::asc::std::__fp_get_storage(x) & 0x7fffffffU;
    const unsigned ay = ::asc::std::__fp_get_storage(y) & 0x7fffffffU;
    const unsigned hi = ax > ay ? ax : ay;
    if ((hi >> 23U) == 254U) {
        if (__hypot_overflows(hi, ax > ay ? ay : ax, 0U)) {
            return ::asc::std::__fp_from_storage<float>(0x7f800000U);
        }
        return result > 0x1.fffffep127F ? 0x1.fffffep127F : result;
    }
#endif
    return result;
}

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR float hypotf(
    float x, float y) noexcept
{
    return ::asc::std::hypot(x, y);
}

//! @brief Three-dimensional hypotenuse sqrt(x*x+y*y+z*z): two two-argument
//! layers composed, no intermediate overflow/underflow.
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR float hypot(
    float x, float y, float z) noexcept
{
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
    constexpr unsigned infinity_bits = 0x7f800000U;
    const unsigned ax = ::asc::std::__fp_get_storage(x) & 0x7fffffffU;
    const unsigned ay = ::asc::std::__fp_get_storage(y) & 0x7fffffffU;
    const unsigned az = ::asc::std::__fp_get_storage(z) & 0x7fffffffU;
    if (ax == infinity_bits || ay == infinity_bits || az == infinity_bits) {
        return ::asc::std::__fp_from_storage<float>(infinity_bits);
    }
    if (ax > infinity_bits || ay > infinity_bits || az > infinity_bits) {
        return ::asc::std::__fp_from_storage<float>(0x7fc00000U);
    }
    const unsigned large = ax > ay ? ax : ay;
    const unsigned small = ax > ay ? ay : ax;
    const unsigned hi = large > az ? large : az;
    const unsigned lo = small < az ? small : az;
    const unsigned mid = ax ^ ay ^ az ^ hi ^ lo;
    if ((hi >> 23U) == 254U && __hypot_overflows(hi, mid, lo)) {
        return ::asc::std::__fp_from_storage<float>(infinity_bits);
    }
    const float pair =
        ::asc::std::hypot(::asc::std::__fp_from_storage<float>(lo), ::asc::std::__fp_from_storage<float>(mid));
    const float result = ::asc::std::hypot(pair, ::asc::std::__fp_from_storage<float>(hi));
    return result > 0x1.fffffep127F ? 0x1.fffffep127F : result;
#else
    return ::asc::std::hypot(::asc::std::hypot(x, y), z);
#endif
}

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR float hypotf(
    float x, float y, float z) noexcept
{
    return ::asc::std::hypot(x, y, z);
}

//! @brief Extended floating point (half/bfloat16/fp8 family) hypot: transits
//! through float precision, returns in the original format.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR Tp hypot(
    Tp x, Tp y) noexcept
{
    return ::asc::std::__fp_cast<Tp>(
        ::asc::std::hypot(::asc::std::__fp_cast<float>(x), ::asc::std::__fp_cast<float>(y)));
}

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API CANN_ASC_STL_DETAIL_CMATH_RUNTIME_CONSTEXPR Tp hypot(
    Tp x, Tp y, Tp z) noexcept
{
    return ::asc::std::__fp_cast<Tp>(::asc::std::hypot(
        ::asc::std::__fp_cast<float>(x), ::asc::std::__fp_cast<float>(y), ::asc::std::__fp_cast<float>(z)));
}

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
// Full host type surface: double/long double primary names, the l-suffix
// alias, and mixed-type promote (a mixed int+float call normalizes to the
// common width through __promote_t, same shape as libstdc++).

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr double hypot(double x, double y) noexcept
{
    return __builtin_hypot(x, y);
}

#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr long double hypot(long double x, long double y) noexcept
{
    return __builtin_hypotl(x, y);
}

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr long double hypotl(long double x, long double y) noexcept
{
    return __builtin_hypotl(x, y);
}
#endif  // CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()

//! @brief hypot over two arithmetic operands of different types: both promote
//! to the common width first.
template <class Tp, class Up, ::asc::std::enable_if_t<is_arithmetic_v<Tp> && is_arithmetic_v<Up>, int> = 0>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr __promote_t<Tp, Up> hypot(Tp x, Up y) noexcept
{
    using result_type = __promote_t<Tp, Up>;
    static_assert(!(is_same_v<Tp, result_type> && is_same_v<Up, result_type>));
    return ::asc::std::hypot(static_cast<result_type>(x), static_cast<result_type>(y));
}

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr double hypot(double x, double y, double z) noexcept
{
    return __builtin_hypot(__builtin_hypot(x, y), z);
}

#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr long double hypot(
    long double x, long double y, long double z) noexcept
{
    return __builtin_hypotl(__builtin_hypotl(x, y), z);
}

CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr long double hypotl(
    long double x, long double y, long double z) noexcept
{
    return ::asc::std::hypot(x, y, z);
}
#endif  // CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()

//! @brief hypot over three arithmetic operands of different types: all promote
//! to the common width first.
template <class Tp, class Up, class Vp,
    ::asc::std::enable_if_t<is_arithmetic_v<Tp> && is_arithmetic_v<Up> && is_arithmetic_v<Vp>, int> = 0>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_API constexpr __promote_t<Tp, Up, Vp> hypot(Tp x, Up y, Vp z) noexcept
{
    using result_type = __promote_t<Tp, Up, Vp>;
    static_assert(!(is_same_v<Tp, result_type> && is_same_v<Up, result_type> && is_same_v<Vp, result_type>));
    return ::asc::std::hypot(static_cast<result_type>(x), static_cast<result_type>(y), static_cast<result_type>(z));
}

#endif  // !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_hypot_h
