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

#pragma once

#include <asc/std/bit>
#include <asc/std/cmath>
#include <asc/std/type_traits>

namespace asc_stl_test_cmath::scalar_boundaries {
namespace s = ::asc::std;

CANN_ASC_STL_API bool near(float actual, float expected)
{
    return s::fabs(actual - expected) <= 0.00002F;
}

#if asc_stl_lib_detail_device_compilation()
template <class T, class = void>
struct explicit_acos : s::false_type {};

template <class T>
struct explicit_acos<T, s::void_t<decltype(s::acos<T>(T{}))>> : s::true_type {};

static_assert(!explicit_acos<int>::value);
static_assert(s::is_same_v<decltype(s::acos(1)), float>);
#endif

constexpr unsigned case_count = 133;

template <class Tanh>
CANN_ASC_STL_API int check_tanh(Tanh evaluate, float one, unsigned offset)
{
    const float inf = s::bit_cast<float>(0x7f800000U + offset);
    if (evaluate(-inf) != -one || evaluate(inf) != one)
        return 1;
    if (!s::isnan(evaluate(s::bit_cast<float>(0x7fc00001U + offset))))
        return 2;
    // Signed zeros, subnormal endpoints, the minimum normal and the 2^-12 crossover.
    const unsigned inputs[] = {0U, 1U, 0x007fffffU, 0x00800000U, 0x397fffffU, 0x39800000U, 0x39800001U};
    for (unsigned magnitude : inputs) {
        const unsigned bits = magnitude + offset;
        const unsigned negative = bits | 0x80000000U;
        if (s::bit_cast<unsigned>(evaluate(s::bit_cast<float>(bits))) != bits ||
            s::bit_cast<unsigned>(evaluate(s::bit_cast<float>(negative))) != negative)
            return 3;
    }
    // Binary32 roundings of tanh(1/8), tanh(1/4) and tanh(1), from the real-valued formula.
    if (!(s::fabs(evaluate(0.125F * one) - 0.12435300177F) <= 0x1p-26F) ||
        !(s::fabs(evaluate(-0.25F * one) + 0.2449186624F) <= 0x1p-22F))
        return 4;
    if (!near(evaluate(one), 0.761594156F) || evaluate(-one) != -evaluate(one))
        return 5;
    return 0;
}

// A nonzero result identifies the first failing expectation within this case.
CANN_ASC_STL_API asc_stl_lib_detail_no_inline int check(unsigned which, float one)
{
    // Hardware passes one through device memory. Offset zero preserves the target bit
    // patterns while requiring instructions to classify and transform runtime inputs.
    const unsigned offset = static_cast<unsigned>(one) - 1U;
    const float inf = s::bit_cast<float>(0x7f800000U + offset);
    const float qnan = s::bit_cast<float>(0x7fc00001U + offset);
    const float nz = s::bit_cast<float>(0x80000000U + offset);
    const float tiny = s::bit_cast<float>(1U + offset);
    switch (which) {
        case 0: {  // FP_INFINITE
            if (!(s::fpclassify(inf) == FP_INFINITE))
                return 1;
            if (!(s::fpclassify(one) != FP_INFINITE))
                return 2;
            return 0;
        }
        case 1: {  // FP_NAN
            if (!(s::fpclassify(qnan) == FP_NAN))
                return 1;
            if (!(s::fpclassify(inf) != FP_NAN))
                return 2;
            return 0;
        }
        case 2: {  // FP_NORMAL
            if (!(s::fpclassify(one) == FP_NORMAL))
                return 1;
            if (!(s::fpclassify(tiny) != FP_NORMAL))
                return 2;
            return 0;
        }
        case 3: {  // FP_SUBNORMAL
            if (!(s::fpclassify(tiny) == FP_SUBNORMAL))
                return 1;
            if (!(s::fpclassify(one) != FP_SUBNORMAL))
                return 2;
            return 0;
        }
        case 4: {  // FP_ZERO
            if (!(s::fpclassify(nz) == FP_ZERO))
                return 1;
            if (!(s::fpclassify(tiny) != FP_ZERO))
                return 2;
            return 0;
        }
        case 5: {  // INFINITY
            if (!(s::isinf(INFINITY)))
                return 1;
            if (!(!s::isfinite(INFINITY)))
                return 2;
            if (!(!s::signbit(INFINITY)))
                return 3;
            return 0;
        }
        case 6: {  // NAN
            if (!(s::isnan(NAN)))
                return 1;
            if (!(!s::isfinite(NAN)))
                return 2;
            if (!(!s::isinf(NAN)))
                return 3;
            return 0;
        }
        case 7: {  // abs
            if (!(s::abs(-one) == one))
                return 1;
            if (!(s::bit_cast<unsigned>(s::abs(nz)) == 0))
                return 2;
            return 0;
        }
        case 8: {  // acos
            if (!(near(s::acos(-one), 3.14159265F)))
                return 1;
            if (!(s::isnan(s::acos(2 * one))))
                return 2;
            return 0;
        }
        case 9: {  // acosf
            if (!(near(s::acosf(-one), 3.14159265F)))
                return 1;
            if (!(s::isnan(s::acosf(2 * one))))
                return 2;
            return 0;
        }
        case 10: {  // acosh
            if (!(s::acosh(one) == 0))
                return 1;
            if (!(s::isnan(s::acosh(one - 1))))
                return 2;
            return 0;
        }
        case 11: {  // acoshf
            if (!(s::acoshf(one) == 0))
                return 1;
            if (!(s::isnan(s::acoshf(one - 1))))
                return 2;
            return 0;
        }
        case 12: {  // asin
            if (!(near(s::asin(-one), -1.57079633F)))
                return 1;
            if (!(s::isnan(s::asin(2 * one))))
                return 2;
            return 0;
        }
        case 13: {  // asinf
            if (!(near(s::asinf(-one), -1.57079633F)))
                return 1;
            if (!(s::isnan(s::asinf(2 * one))))
                return 2;
            return 0;
        }
        case 14: {  // asinh
            if (!(near(s::asinh(-one), -0.88137359F)))
                return 1;
            if (!(s::asinh(one - 1) == 0))
                return 2;
            return 0;
        }
        case 15: {  // asinhf
            if (!(near(s::asinhf(-one), -0.88137359F)))
                return 1;
            if (!(s::asinhf(one - 1) == 0))
                return 2;
            return 0;
        }
        case 16: {  // atan
            if (!(near(s::atan(-inf), -1.57079633F)))
                return 1;
            if (!(near(s::atan(one), 0.78539816F)))
                return 2;
            return 0;
        }
        case 17: {  // atanf
            if (!(near(s::atanf(-inf), -1.57079633F)))
                return 1;
            if (!(near(s::atanf(one), 0.78539816F)))
                return 2;
            return 0;
        }
        case 18: {  // atan2
            if (!(near(s::atan2(nz, -one), -3.14159265F)))
                return 1;
            if (!(s::isnan(s::atan2(qnan, one))))
                return 2;
            return 0;
        }
        case 19: {  // atan2f
            if (!(near(s::atan2f(nz, -one), -3.14159265F)))
                return 1;
            if (!(s::isnan(s::atan2f(qnan, one))))
                return 2;
            return 0;
        }
        case 20: {  // atanh
            if (!(s::isinf(s::atanh(-one)) && s::signbit(s::atanh(-one))))
                return 1;
            if (!(s::isnan(s::atanh(2 * one))))
                return 2;
            return 0;
        }
        case 21: {  // atanhf
            if (!(s::isinf(s::atanhf(-one)) && s::signbit(s::atanhf(-one))))
                return 1;
            if (!(s::isnan(s::atanhf(2 * one))))
                return 2;
            return 0;
        }
        case 22: {  // cbrt
            if (!(near(s::cbrt(-8 * one), -2.0F)))
                return 1;
            if (!(s::cbrt(one - 1) == 0))
                return 2;
            return 0;
        }
        case 23: {  // cbrtf
            if (!(near(s::cbrtf(-8 * one), -2.0F)))
                return 1;
            if (!(s::cbrtf(one - 1) == 0))
                return 2;
            return 0;
        }
        case 24: {  // ceil
            if (!(s::ceil(-1.25F * one) == -1))
                return 1;
            if (!(s::ceil(one) == one))
                return 2;
            return 0;
        }
        case 25: {  // ceilf
            if (!(s::ceilf(-1.25F * one) == -1))
                return 1;
            if (!(s::ceilf(one) == one))
                return 2;
            return 0;
        }
        case 26: {  // copysign
            if (!(s::bit_cast<unsigned>(s::copysign(0.0F, -one)) == 0x80000000U))
                return 1;
            if (!(s::copysign(-one, 0.0F) == one))
                return 2;
            return 0;
        }
        case 27: {  // copysignf
            if (!(s::bit_cast<unsigned>(s::copysignf(0.0F, -one)) == 0x80000000U))
                return 1;
            if (!(s::copysignf(-one, 0.0F) == one))
                return 2;
            return 0;
        }
        case 28: {  // cos
            if (!(s::cos(nz) == one))
                return 1;
            if (!(s::isnan(s::cos(inf))))
                return 2;
            return 0;
        }
        case 29: {  // cosf
            if (!(s::cosf(nz) == one))
                return 1;
            if (!(s::isnan(s::cosf(inf))))
                return 2;
            return 0;
        }
        case 30: {  // cosh
            if (!(near(s::cosh(-one), 1.54308063F)))
                return 1;
            // Inspect the materialized binary32 result of the SIMT math call.
            const volatile float negative = s::cosh(-inf);
            const volatile float positive = s::cosh(inf);
            if (s::bit_cast<unsigned>(static_cast<float>(negative)) != 0x7f800000U ||
                s::bit_cast<unsigned>(static_cast<float>(positive)) != 0x7f800000U)
                return 2;
            return 0;
        }
        case 31: {  // coshf
            if (!(near(s::coshf(-one), 1.54308063F)))
                return 1;
            const volatile float negative = s::coshf(-inf);
            const volatile float positive = s::coshf(inf);
            if (s::bit_cast<unsigned>(static_cast<float>(negative)) != 0x7f800000U ||
                s::bit_cast<unsigned>(static_cast<float>(positive)) != 0x7f800000U)
                return 2;
            return 0;
        }
        case 32: {  // erf
            if (!(near(s::erf(-one), -0.84270079F)))
                return 1;
            if (!(s::erf(inf) == one))
                return 2;
            return 0;
        }
        case 33: {  // erff
            if (!(near(s::erff(-one), -0.84270079F)))
                return 1;
            if (!(s::erff(inf) == one))
                return 2;
            return 0;
        }
        case 34: {  // erfc
            if (!(near(s::erfc(-one), 1.84270079F)))
                return 1;
            if (!(s::erfc(inf) == 0))
                return 2;
            return 0;
        }
        case 35: {  // erfcf
            if (!(near(s::erfcf(-one), 1.84270079F)))
                return 1;
            if (!(s::erfcf(inf) == 0))
                return 2;
            return 0;
        }
        case 36: {  // exp
            if (!(s::exp(-inf) == 0))
                return 1;
            if (!(near(s::exp(-one), 0.36787944F)))
                return 2;
            return 0;
        }
        case 37: {  // expf
            if (!(s::expf(-inf) == 0))
                return 1;
            if (!(near(s::expf(-one), 0.36787944F)))
                return 2;
            return 0;
        }
        case 38: {  // exp2
            if (!(s::exp2(-inf) == 0))
                return 1;
            if (!(s::exp2(-one) == 0.5F))
                return 2;
            return 0;
        }
        case 39: {  // exp2f
            if (!(s::exp2f(-inf) == 0))
                return 1;
            if (!(s::exp2f(-one) == 0.5F))
                return 2;
            return 0;
        }
        case 40: {  // expm1
            if (!(s::expm1(-inf) == -one))
                return 1;
            if (!(near(s::expm1(-one), -0.63212056F)))
                return 2;
            return 0;
        }
        case 41: {  // expm1f
            if (!(s::expm1f(-inf) == -one))
                return 1;
            if (!(near(s::expm1f(-one), -0.63212056F)))
                return 2;
            return 0;
        }
        case 42: {  // fabs
            if (!(s::bit_cast<unsigned>(s::fabs(nz)) == 0))
                return 1;
            if (!(s::fabs(-inf) == inf))
                return 2;
            return 0;
        }
        case 43: {  // fabsf
            if (!(s::bit_cast<unsigned>(s::fabsf(nz)) == 0))
                return 1;
            if (!(s::fabsf(-inf) == inf))
                return 2;
            return 0;
        }
        case 44: {  // fdim
            if (!(s::fdim(-one, one) == 0))
                return 1;
            if (!(s::isnan(s::fdim(qnan, one))))
                return 2;
            return 0;
        }
        case 45: {  // fdimf
            if (!(s::fdimf(-one, one) == 0))
                return 1;
            if (!(s::isnan(s::fdimf(qnan, one))))
                return 2;
            return 0;
        }
        case 46: {  // floor
            if (!(s::floor(-1.25F * one) == -2))
                return 1;
            if (!(s::floor(one) == one))
                return 2;
            return 0;
        }
        case 47: {  // floorf
            if (!(s::floorf(-1.25F * one) == -2))
                return 1;
            if (!(s::floorf(one) == one))
                return 2;
            return 0;
        }
        case 48: {  // fma
            if (!(s::fma(-2 * one, 3.0F, 6.0F) == 0))
                return 1;
            if (!(s::isnan(s::fma(qnan, one, one))))
                return 2;
            if (!(s::fma(0x1.000002p0F * one, 0x1.fffffep-1F, -1.0F) == 0x1.fffffcp-25F))
                return 3;
            return 0;
        }
        case 49: {  // fmaf
            if (!(s::fmaf(-2 * one, 3.0F, 6.0F) == 0))
                return 1;
            if (!(s::isnan(s::fmaf(qnan, one, one))))
                return 2;
            if (!(s::fmaf(0x1.000002p0F * one, 0x1.fffffep-1F, -1.0F) == 0x1.fffffcp-25F))
                return 3;
            return 0;
        }
        case 50: {  // fmax
            if (!(s::fmax(qnan, -one) == -one))
                return 1;
            if (!(s::fmax(-2 * one, -one) == -one))
                return 2;
            return 0;
        }
        case 51: {  // fmaxf
            if (!(s::fmaxf(qnan, -one) == -one))
                return 1;
            if (!(s::fmaxf(-2 * one, -one) == -one))
                return 2;
            return 0;
        }
        case 52: {  // fmin
            if (!(s::fmin(-one, qnan) == -one))
                return 1;
            if (!(s::fmin(-2 * one, -one) == -2))
                return 2;
            return 0;
        }
        case 53: {  // fminf
            if (!(s::fminf(-one, qnan) == -one))
                return 1;
            if (!(s::fminf(-2 * one, -one) == -2))
                return 2;
            return 0;
        }
        case 54: {  // fmod
            if (!(s::fmod(-7 * one, 2.0F) == -one))
                return 1;
            if (!(s::isnan(s::fmod(one, 0.0F))))
                return 2;
            return 0;
        }
        case 55: {  // fmodf
            if (!(s::fmodf(-7 * one, 2.0F) == -one))
                return 1;
            if (!(s::isnan(s::fmodf(one, 0.0F))))
                return 2;
            return 0;
        }
        case 56: {  // fpclassify
            if (!(s::fpclassify(nz) == FP_ZERO))
                return 1;
            if (!(s::fpclassify(tiny) == FP_SUBNORMAL))
                return 2;
            if (!(s::fpclassify(qnan) == FP_NAN))
                return 3;
            return 0;
        }
        case 57: {  // frexp
            int exponent = -99;
            if (!(s::frexp(-8 * one, &exponent) == -0.5F && exponent == 4))
                return 1;
            if (!(s::frexp(0.0F, &exponent) == 0.0F && exponent == 0))
                return 2;
            return 0;
        }
        case 58: {  // frexpf
            int exponent = -99;
            if (!(s::frexpf(-8 * one, &exponent) == -0.5F && exponent == 4))
                return 1;
            if (!(s::frexpf(0.0F, &exponent) == 0.0F && exponent == 0))
                return 2;
            return 0;
        }
        case 59: {  // hypot
            if (!(s::hypot(-3 * one, 4.0F) == 5.0F))
                return 1;
            if (!(s::hypot(nz, 0.0F) == 0))
                return 2;
            return 0;
        }
        case 60: {  // hypotf
            if (!(s::hypotf(-3 * one, 4.0F) == 5.0F))
                return 1;
            if (!(s::hypotf(nz, 0.0F) == 0))
                return 2;
            return 0;
        }
        case 61: {  // ilogb
            if (!(s::ilogb(nz) == FP_ILOGB0))
                return 1;
            if (!(s::ilogb(qnan) == FP_ILOGBNAN))
                return 2;
            if (!(s::ilogb(0.125F * one) == -3))
                return 3;
            return 0;
        }
        case 62: {  // ilogbf
            if (!(s::ilogbf(nz) == FP_ILOGB0))
                return 1;
            if (!(s::ilogbf(qnan) == FP_ILOGBNAN))
                return 2;
            if (!(s::ilogbf(0.125F * one) == -3))
                return 3;
            return 0;
        }
        case 63: {  // isfinite
            if (!(s::isfinite(-one)))
                return 1;
            if (!(!s::isfinite(inf)))
                return 2;
            return 0;
        }
        case 64: {  // isinf
            if (!(s::isinf(-inf)))
                return 1;
            if (!(!s::isinf(qnan)))
                return 2;
            return 0;
        }
        case 65: {  // isnan
            if (!(s::isnan(qnan)))
                return 1;
            if (!(!s::isnan(inf)))
                return 2;
            return 0;
        }
        case 66: {  // isnormal
            if (!(s::isnormal(one)))
                return 1;
            if (!(!s::isnormal(tiny)))
                return 2;
            return 0;
        }
        case 67: {  // isgreater
            if (!(s::isgreater(one, -one)))
                return 1;
            if (!(!s::isgreater(one, one)))
                return 2;
            if (!(!s::isgreater(qnan, one)))
                return 3;
            return 0;
        }
        case 68: {  // isless
            if (!(s::isless(-one, one)))
                return 1;
            if (!(!s::isless(one, one)))
                return 2;
            if (!(!s::isless(qnan, one)))
                return 3;
            return 0;
        }
        case 69: {  // isgreaterequal
            if (!(s::isgreaterequal(nz, 0.0F)))
                return 1;
            if (!(!s::isgreaterequal(-one, one)))
                return 2;
            if (!(!s::isgreaterequal(qnan, one)))
                return 3;
            return 0;
        }
        case 70: {  // islessequal
            if (!(s::islessequal(nz, 0.0F)))
                return 1;
            if (!(!s::islessequal(one, -one)))
                return 2;
            if (!(!s::islessequal(qnan, one)))
                return 3;
            return 0;
        }
        case 71: {  // islessgreater
            if (!(s::islessgreater(one, -one)))
                return 1;
            if (!(!s::islessgreater(nz, 0.0F)))
                return 2;
            if (!(!s::islessgreater(qnan, one)))
                return 3;
            return 0;
        }
        case 72: {  // isunordered
            if (!(s::isunordered(qnan, one)))
                return 1;
            if (!(s::isunordered(one, qnan)))
                return 2;
            if (!(!s::isunordered(nz, 0.0F)))
                return 3;
            return 0;
        }
        case 73: {  // ldexp
            if (!(s::ldexp(-one, -2) == -0.25F))
                return 1;
            if (!(s::bit_cast<unsigned>(s::ldexp(nz, 4)) == 0x80000000U))
                return 2;
            return 0;
        }
        case 74: {  // ldexpf
            if (!(s::ldexpf(-one, -2) == -0.25F))
                return 1;
            if (!(s::bit_cast<unsigned>(s::ldexpf(nz, 4)) == 0x80000000U))
                return 2;
            return 0;
        }
        case 75: {  // lerp
            if (!(s::lerp(-one, one, 0.0F) == -one))
                return 1;
            if (!(s::lerp(-one, one, one) == one))
                return 2;
            if (!(s::lerp(-one, one, 1.5F) == 2.0F))
                return 3;
            return 0;
        }
        case 76: {  // lgamma
            if (!(near(s::lgamma(one), 0.0F)))
                return 1;
            if (!(s::isinf(s::lgamma(0.0F)) && !s::signbit(s::lgamma(0.0F))))
                return 2;
            return 0;
        }
        case 77: {  // lgammaf
            if (!(near(s::lgammaf(one), 0.0F)))
                return 1;
            if (!(s::isinf(s::lgammaf(0.0F)) && !s::signbit(s::lgammaf(0.0F))))
                return 2;
            return 0;
        }
        case 78: {  // llrint
            if (!(s::llrint(-1.5F * one) == -2))
                return 1;
            if (!(s::llrint(2.5F * one) == 2))
                return 2;
            return 0;
        }
        case 79: {  // llrintf
            if (!(s::llrintf(-1.5F * one) == -2))
                return 1;
            if (!(s::llrintf(2.5F * one) == 2))
                return 2;
            return 0;
        }
        case 80: {  // lrint
            if (!(s::lrint(-1.5F * one) == -2))
                return 1;
            if (!(s::lrint(2.5F * one) == 2))
                return 2;
            return 0;
        }
        case 81: {  // lrintf
            if (!(s::lrintf(-1.5F * one) == -2))
                return 1;
            if (!(s::lrintf(2.5F * one) == 2))
                return 2;
            return 0;
        }
        case 82: {  // llround
            if (!(s::llround(-1.5F * one) == -2))
                return 1;
            if (!(s::llround(2.5F * one) == 3))
                return 2;
            return 0;
        }
        case 83: {  // llroundf
            if (!(s::llroundf(-1.5F * one) == -2))
                return 1;
            if (!(s::llroundf(2.5F * one) == 3))
                return 2;
            return 0;
        }
        case 84: {  // lround
            if (!(s::lround(-1.5F * one) == -2))
                return 1;
            if (!(s::lround(2.5F * one) == 3))
                return 2;
            return 0;
        }
        case 85: {  // lroundf
            if (!(s::lroundf(-1.5F * one) == -2))
                return 1;
            if (!(s::lroundf(2.5F * one) == 3))
                return 2;
            return 0;
        }
        case 86: {  // log
            if (!(s::log(one) == 0))
                return 1;
            if (!(s::isinf(s::log(nz)) && s::signbit(s::log(nz))))
                return 2;
            if (!(s::isnan(s::log(-one))))
                return 3;
            return 0;
        }
        case 87: {  // logf
            if (!(s::logf(one) == 0))
                return 1;
            if (!(s::isinf(s::logf(nz)) && s::signbit(s::logf(nz))))
                return 2;
            if (!(s::isnan(s::logf(-one))))
                return 3;
            return 0;
        }
        case 88: {  // log10
            if (!(s::log10(one) == 0))
                return 1;
            if (!(s::isinf(s::log10(nz)) && s::signbit(s::log10(nz))))
                return 2;
            if (!(s::isnan(s::log10(-one))))
                return 3;
            return 0;
        }
        case 89: {  // log10f
            if (!(s::log10f(one) == 0))
                return 1;
            if (!(s::isinf(s::log10f(nz)) && s::signbit(s::log10f(nz))))
                return 2;
            if (!(s::isnan(s::log10f(-one))))
                return 3;
            return 0;
        }
        case 90: {  // log2
            if (!(s::log2(one) == 0))
                return 1;
            if (!(s::isinf(s::log2(nz)) && s::signbit(s::log2(nz))))
                return 2;
            if (!(s::isnan(s::log2(-one))))
                return 3;
            return 0;
        }
        case 91: {  // log2f
            if (!(s::log2f(one) == 0))
                return 1;
            if (!(s::isinf(s::log2f(nz)) && s::signbit(s::log2f(nz))))
                return 2;
            if (!(s::isnan(s::log2f(-one))))
                return 3;
            return 0;
        }
        case 92: {  // log1p
            if (!(s::isinf(s::log1p(-one)) && s::signbit(s::log1p(-one))))
                return 1;
            if (!(s::isnan(s::log1p(-2 * one))))
                return 2;
            return 0;
        }
        case 93: {  // log1pf
            if (!(s::isinf(s::log1pf(-one)) && s::signbit(s::log1pf(-one))))
                return 1;
            if (!(s::isnan(s::log1pf(-2 * one))))
                return 2;
            return 0;
        }
        case 94: {  // logb
            if (!(s::logb(-8 * one) == 3))
                return 1;
            if (!(s::isinf(s::logb(nz)) && s::signbit(s::logb(nz))))
                return 2;
            return 0;
        }
        case 95: {  // logbf
            if (!(s::logbf(-8 * one) == 3))
                return 1;
            if (!(s::isinf(s::logbf(nz)) && s::signbit(s::logbf(nz))))
                return 2;
            return 0;
        }
        case 96: {  // modf
            float integral = 8.0F;
            if (!(s::modf(-1.5F * one, &integral) == -0.5F && integral == -one))
                return 1;
            if (!(s::bit_cast<unsigned>(s::modf(nz, &integral)) == 0x80000000U &&
                    s::bit_cast<unsigned>(integral) == 0x80000000U))
                return 2;
            return 0;
        }
        case 97: {  // modff
            float integral = 8.0F;
            if (!(s::modff(-1.5F * one, &integral) == -0.5F && integral == -one))
                return 1;
            if (!(s::bit_cast<unsigned>(s::modff(nz, &integral)) == 0x80000000U &&
                    s::bit_cast<unsigned>(integral) == 0x80000000U))
                return 2;
            return 0;
        }
        case 98: {  // nanf
            const char invalid[] = {static_cast<char>('x' + offset), '\0'};
            const char payload[] = {'0', 'x', '2', static_cast<char>('a' + offset), '\0'};
            if (!(s::isnan(s::nanf(invalid))))
                return 1;
#if asc_stl_lib_detail_device_compilation()
            if (s::bit_cast<unsigned>(s::nanf(payload)) != 0x7fc0002aU)
                return 2;
#else
            if (!s::isnan(s::nanf(payload)))
                return 2;
#endif
            return 0;
        }
        case 99: {  // acos_integral
            if (!(near(s::acos(-static_cast<int>(one)), 3.14159265F)))
                return 1;
            if (!(s::isnan(s::acos(2 * static_cast<int>(one)))))
                return 2;
            return 0;
        }
        case 100: {  // nearbyint
            if (!(s::nearbyint(-2.5F * one) == -2))
                return 1;
            if (!(s::nearbyint(1.5F * one) == 2))
                return 2;
            if (!(s::bit_cast<unsigned>(s::nearbyint(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 101: {  // nearbyintf
            if (!(s::nearbyintf(-2.5F * one) == -2))
                return 1;
            if (!(s::nearbyintf(1.5F * one) == 2))
                return 2;
            if (!(s::bit_cast<unsigned>(s::nearbyintf(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 102: {  // nextafter
            if (!(s::bit_cast<unsigned>(s::nextafter(nz, -one)) == 0x80000001U))
                return 1;
            if (!(s::bit_cast<unsigned>(s::nextafter(one, inf)) == 0x3f800001U))
                return 2;
            if (!(s::isnan(s::nextafter(qnan, one))))
                return 3;
            if (s::bit_cast<unsigned>(s::nextafter(-one, -inf)) != 0xbf800001U)
                return 4;
            if (s::bit_cast<unsigned>(s::nextafter(-inf, one)) != 0xff7fffffU)
                return 5;
            return 0;
        }
        case 103: {  // nextafterf
            if (!(s::bit_cast<unsigned>(s::nextafterf(nz, -one)) == 0x80000001U))
                return 1;
            if (!(s::bit_cast<unsigned>(s::nextafterf(one, inf)) == 0x3f800001U))
                return 2;
            if (!(s::isnan(s::nextafterf(qnan, one))))
                return 3;
            return 0;
        }
        case 104: {  // pow
            if (!(s::pow(-2 * one, 3.0F) == -8))
                return 1;
            if (!(s::pow(qnan, one - 1) == 1))
                return 2;
            if (!(s::isnan(s::pow(-one, 0.5F))))
                return 3;
            return 0;
        }
        case 105: {  // powf
            if (!(s::powf(-2 * one, 3.0F) == -8))
                return 1;
            if (!(s::powf(qnan, one - 1) == 1))
                return 2;
            if (!(s::isnan(s::powf(-one, 0.5F))))
                return 3;
            return 0;
        }
        case 106: {  // remainder
            if (!(s::remainder(7 * one, 2.0F) == -one))
                return 1;
            if (!(s::remainder(-7 * one, 2.0F) == one))
                return 2;
            if (!(s::isnan(s::remainder(one, 0.0F))))
                return 3;
            return 0;
        }
        case 107: {  // remainderf
            if (!(s::remainderf(7 * one, 2.0F) == -one))
                return 1;
            if (!(s::remainderf(-7 * one, 2.0F) == one))
                return 2;
            if (!(s::isnan(s::remainderf(one, 0.0F))))
                return 3;
            return 0;
        }
        case 108: {  // remquo
            int quotient = 0;
            if (!(s::remquo(7 * one, 2.0F, &quotient) == -one && quotient > 0 && (quotient & 7) == 4))
                return 1;
            if (!(s::remquo(-7 * one, 2.0F, &quotient) == one && quotient < 0 && ((-quotient) & 7) == 4))
                return 2;
            if (!(s::isnan(s::remquo(one, 0.0F, &quotient))))
                return 3;
            return 0;
        }
        case 109: {  // remquof
            int quotient = 0;
            if (!(s::remquof(7 * one, 2.0F, &quotient) == -one && quotient > 0 && (quotient & 7) == 4))
                return 1;
            if (!(s::remquof(-7 * one, 2.0F, &quotient) == one && quotient < 0 && ((-quotient) & 7) == 4))
                return 2;
            if (!(s::isnan(s::remquof(one, 0.0F, &quotient))))
                return 3;
            return 0;
        }
        case 110: {  // rint
            if (!(s::rint(2.5F * one) == 2))
                return 1;
            if (!(s::rint(-1.5F * one) == -2))
                return 2;
            if (!(s::bit_cast<unsigned>(s::rint(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 111: {  // rintf
            if (!(s::rintf(2.5F * one) == 2))
                return 1;
            if (!(s::rintf(-1.5F * one) == -2))
                return 2;
            if (!(s::bit_cast<unsigned>(s::rintf(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 112: {  // round
            if (!(s::round(2.5F * one) == 3))
                return 1;
            if (!(s::round(-2.5F * one) == -3))
                return 2;
            if (!(s::bit_cast<unsigned>(s::round(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 113: {  // roundf
            if (!(s::roundf(2.5F * one) == 3))
                return 1;
            if (!(s::roundf(-2.5F * one) == -3))
                return 2;
            if (!(s::bit_cast<unsigned>(s::roundf(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 114: {  // scalbln
            if (!(s::scalbln(-one, -2L) == -0.25F))
                return 1;
            if (!(s::isinf(s::scalbln(one, 128L)) && !s::signbit(s::scalbln(one, 128L))))
                return 2;
            if (!(s::bit_cast<unsigned>(s::scalbln(nz, 3L)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 115: {  // scalblnf
            if (!(s::scalblnf(-one, -2L) == -0.25F))
                return 1;
            if (!(s::isinf(s::scalblnf(one, 128L)) && !s::signbit(s::scalblnf(one, 128L))))
                return 2;
            if (!(s::bit_cast<unsigned>(s::scalblnf(nz, 3L)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 116: {  // scalbn
            if (!(s::scalbn(-one, -2) == -0.25F))
                return 1;
            if (!(s::isinf(s::scalbn(one, 128)) && !s::signbit(s::scalbn(one, 128))))
                return 2;
            if (!(s::bit_cast<unsigned>(s::scalbn(nz, 3)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 117: {  // scalbnf
            if (!(s::scalbnf(-one, -2) == -0.25F))
                return 1;
            if (!(s::isinf(s::scalbnf(one, 128)) && !s::signbit(s::scalbnf(one, 128))))
                return 2;
            if (!(s::bit_cast<unsigned>(s::scalbnf(nz, 3)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 118: {  // signbit
            if (!(s::signbit(nz)))
                return 1;
            if (!(!s::signbit(one - 1)))
                return 2;
            if (!(s::signbit(-inf)))
                return 3;
            if (!(!s::signbit(qnan)))
                return 4;
            return 0;
        }
        case 119: {  // sin
            if (!(s::bit_cast<unsigned>(s::sin(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::sin(inf))))
                return 2;
            if (!(near(s::sin(-one), -0.841470985F)))
                return 3;
            return 0;
        }
        case 120: {  // sinf
            if (!(s::bit_cast<unsigned>(s::sinf(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::sinf(inf))))
                return 2;
            if (!(near(s::sinf(-one), -0.841470985F)))
                return 3;
            return 0;
        }
        case 121: {  // sinh
            if (!(s::bit_cast<unsigned>(s::sinh(nz)) == 0x80000000U))
                return 1;
            if (!(s::isinf(s::sinh(-inf)) && s::signbit(s::sinh(-inf))))
                return 2;
            if (!(near(s::sinh(-one), -1.175201194F)))
                return 3;
            return 0;
        }
        case 122: {  // sinhf
            if (!(s::bit_cast<unsigned>(s::sinhf(nz)) == 0x80000000U))
                return 1;
            if (!(s::isinf(s::sinhf(-inf)) && s::signbit(s::sinhf(-inf))))
                return 2;
            if (!(near(s::sinhf(-one), -1.175201194F)))
                return 3;
            return 0;
        }
        case 123: {  // sqrt
            if (!(s::bit_cast<unsigned>(s::sqrt(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::sqrt(-one))))
                return 2;
            if (!(s::sqrt(4 * one) == 2))
                return 3;
            return 0;
        }
        case 124: {  // sqrtf
            if (!(s::bit_cast<unsigned>(s::sqrtf(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::sqrtf(-one))))
                return 2;
            if (!(s::sqrtf(4 * one) == 2))
                return 3;
            return 0;
        }
        case 125: {  // tan
            if (!(s::bit_cast<unsigned>(s::tan(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::tan(inf))))
                return 2;
            if (!(near(s::tan(-one), -1.557407725F)))
                return 3;
            return 0;
        }
        case 126: {  // tanf
            if (!(s::bit_cast<unsigned>(s::tanf(nz)) == 0x80000000U))
                return 1;
            if (!(s::isnan(s::tanf(inf))))
                return 2;
            if (!(near(s::tanf(-one), -1.557407725F)))
                return 3;
            return 0;
        }
        case 127:  // tanh
            return check_tanh([](float x) { return s::tanh(x); }, one, offset);
        case 128:  // tanhf
            return check_tanh([](float x) { return s::tanhf(x); }, one, offset);
        case 129: {  // tgamma
            if (!(near(s::tgamma(4 * one), 6.0F)))
                return 1;
            if (!(s::isinf(s::tgamma(nz)) && s::signbit(s::tgamma(nz))))
                return 2;
            if (!(s::isnan(s::tgamma(-one))))
                return 3;
            return 0;
        }
        case 130: {  // tgammaf
            if (!(near(s::tgammaf(4 * one), 6.0F)))
                return 1;
            if (!(s::isinf(s::tgammaf(nz)) && s::signbit(s::tgammaf(nz))))
                return 2;
            if (!(s::isnan(s::tgammaf(-one))))
                return 3;
            return 0;
        }
        case 131: {  // trunc
            if (!(s::trunc(-1.75F * one) == -1))
                return 1;
            if (!(s::trunc(1.75F * one) == 1))
                return 2;
            if (!(s::bit_cast<unsigned>(s::trunc(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        case 132: {  // truncf
            if (!(s::truncf(-1.75F * one) == -1))
                return 1;
            if (!(s::truncf(1.75F * one) == 1))
                return 2;
            if (!(s::bit_cast<unsigned>(s::truncf(nz)) == 0x80000000U))
                return 3;
            return 0;
        }
        default:
            return -1;
    }
}
}  // namespace asc_stl_test_cmath::scalar_boundaries
