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

#include <asc/std/cmath>

#include <cmath>
#include <cstdio>
#include <limits>
#include <type_traits>

#include "device_checks.h"

template <class A, class B>
bool equal_value(A observed, B expected)
{
    if constexpr (std::is_floating_point_v<A> || std::is_floating_point_v<B>) {
        if (std::isnan(expected))
            return std::isnan(observed);
        if (std::isinf(expected) || expected == 0)
            return observed == expected && std::signbit(observed) == std::signbit(expected);
    }
    return observed == expected;
}

#define asc_stl_lib_test_check_value(name, observed, expected)               \
    do {                                                                     \
        if (!equal_value((observed), (expected))) {                          \
            std::fprintf(stderr, "%s differs at line %d\n", name, __LINE__); \
            return false;                                                    \
        }                                                                    \
    } while (false)

#define asc_stl_lib_test_check_math(name, ...) \
    asc_stl_lib_test_check_value(#name, asc::std::name(__VA_ARGS__), std::name(__VA_ARGS__))
#define asc_stl_lib_test_check_c_alias(name, ...) \
    asc_stl_lib_test_check_value(#name, asc::std::name(__VA_ARGS__), ::name(__VA_ARGS__))

template <class T>
bool scalar_overloads(T x)
{
    asc_stl_lib_test_check_math(fabs, x);
    asc_stl_lib_test_check_math(erf, x);
    asc_stl_lib_test_check_math(erfc, x);
    asc_stl_lib_test_check_math(exp, x);
    asc_stl_lib_test_check_math(exp2, x);
    asc_stl_lib_test_check_math(expm1, x);
    asc_stl_lib_test_check_math(tgamma, x);
    asc_stl_lib_test_check_math(lgamma, x);
    asc_stl_lib_test_check_math(sinh, x);
    asc_stl_lib_test_check_math(cosh, x);
    asc_stl_lib_test_check_math(tanh, x);
    asc_stl_lib_test_check_math(asinh, x);
    asc_stl_lib_test_check_math(acosh, x);
    asc_stl_lib_test_check_math(atanh, x);
    asc_stl_lib_test_check_math(asin, x);
    asc_stl_lib_test_check_math(acos, x);
    asc_stl_lib_test_check_math(atan, x);
    asc_stl_lib_test_check_math(sin, x);
    asc_stl_lib_test_check_math(cos, x);
    asc_stl_lib_test_check_math(tan, x);
    asc_stl_lib_test_check_math(sqrt, x);
    asc_stl_lib_test_check_math(cbrt, x);
    asc_stl_lib_test_check_math(log, x);
    asc_stl_lib_test_check_math(log10, x);
    asc_stl_lib_test_check_math(log2, x);
    asc_stl_lib_test_check_math(log1p, x);
    asc_stl_lib_test_check_math(logb, x);
    asc_stl_lib_test_check_math(ceil, x);
    asc_stl_lib_test_check_math(floor, x);
    asc_stl_lib_test_check_math(trunc, x);
    asc_stl_lib_test_check_math(round, x);
    asc_stl_lib_test_check_math(rint, x);
    asc_stl_lib_test_check_math(nearbyint, x);
    asc_stl_lib_test_check_math(fdim, x, T(2));
    asc_stl_lib_test_check_math(pow, x, T(2));
    asc_stl_lib_test_check_math(hypot, x, T(2));
    asc_stl_lib_test_check_math(atan2, x, T(2));
    asc_stl_lib_test_check_math(fmax, x, T(2));
    asc_stl_lib_test_check_math(fmin, x, T(2));
    asc_stl_lib_test_check_math(fmod, x, T(2));
    asc_stl_lib_test_check_math(remainder, x, T(2));
    asc_stl_lib_test_check_math(copysign, x, T(2));
    asc_stl_lib_test_check_math(nextafter, x, T(2));
    asc_stl_lib_test_check_math(fma, x, T(3), T(-2));
    asc_stl_lib_test_check_math(scalbn, x, -7);
    asc_stl_lib_test_check_math(scalbln, x, 4L);
    asc_stl_lib_test_check_math(ldexp, x, 5);
    asc_stl_lib_test_check_math(isnan, x);
    asc_stl_lib_test_check_math(isinf, x);
    asc_stl_lib_test_check_math(isfinite, x);
    asc_stl_lib_test_check_math(isnormal, x);
    asc_stl_lib_test_check_math(fpclassify, x);
    asc_stl_lib_test_check_math(signbit, x);
    if (std::isfinite(x) && x != 0) {
        asc_stl_lib_test_check_math(ilogb, x);
        asc_stl_lib_test_check_math(lround, x);
        asc_stl_lib_test_check_math(llround, x);
        asc_stl_lib_test_check_math(lrint, x);
        asc_stl_lib_test_check_math(llrint, x);
        int exponent = 0, reference = 0;
        const auto fraction = asc::std::frexp(x, &exponent);
        const auto expected = std::frexp(x, &reference);
        asc_stl_lib_test_check_value("frexp fraction", fraction, expected);
        asc_stl_lib_test_check_value("frexp exponent", exponent, reference);
    }
    return true;
}

// Exercise the C99 suffixed spellings independently of the primary overloads.
bool suffixed_functions(float f, long double l)
{
    asc_stl_lib_test_check_c_alias(fabsf, f);
    asc_stl_lib_test_check_c_alias(fabsl, l);
    asc_stl_lib_test_check_c_alias(erff, f);
    asc_stl_lib_test_check_c_alias(erfl, l);
    asc_stl_lib_test_check_c_alias(erfcf, f);
    asc_stl_lib_test_check_c_alias(erfcl, l);
    asc_stl_lib_test_check_c_alias(expf, f);
    asc_stl_lib_test_check_c_alias(expl, l);
    asc_stl_lib_test_check_c_alias(exp2f, f);
    asc_stl_lib_test_check_c_alias(exp2l, l);
    asc_stl_lib_test_check_c_alias(expm1f, f);
    asc_stl_lib_test_check_c_alias(expm1l, l);
    asc_stl_lib_test_check_c_alias(tgammaf, f);
    asc_stl_lib_test_check_c_alias(tgammal, l);
    asc_stl_lib_test_check_c_alias(lgammaf, f);
    asc_stl_lib_test_check_c_alias(lgammal, l);
    asc_stl_lib_test_check_c_alias(sinhf, f);
    asc_stl_lib_test_check_c_alias(sinhl, l);
    asc_stl_lib_test_check_c_alias(coshf, f);
    asc_stl_lib_test_check_c_alias(coshl, l);
    asc_stl_lib_test_check_c_alias(tanhf, f);
    asc_stl_lib_test_check_c_alias(tanhl, l);
    asc_stl_lib_test_check_c_alias(asinhf, f);
    asc_stl_lib_test_check_c_alias(asinhl, l);
    asc_stl_lib_test_check_c_alias(acoshf, f);
    asc_stl_lib_test_check_c_alias(acoshl, l);
    asc_stl_lib_test_check_c_alias(atanhf, f);
    asc_stl_lib_test_check_c_alias(atanhl, l);
    asc_stl_lib_test_check_c_alias(asinf, f);
    asc_stl_lib_test_check_c_alias(asinl, l);
    asc_stl_lib_test_check_c_alias(acosf, f);
    asc_stl_lib_test_check_c_alias(acosl, l);
    asc_stl_lib_test_check_c_alias(atanf, f);
    asc_stl_lib_test_check_c_alias(atanl, l);
    asc_stl_lib_test_check_c_alias(sinf, f);
    asc_stl_lib_test_check_c_alias(sinl, l);
    asc_stl_lib_test_check_c_alias(cosf, f);
    asc_stl_lib_test_check_c_alias(cosl, l);
    asc_stl_lib_test_check_c_alias(tanf, f);
    asc_stl_lib_test_check_c_alias(tanl, l);
    asc_stl_lib_test_check_c_alias(sqrtf, f);
    asc_stl_lib_test_check_c_alias(sqrtl, l);
    asc_stl_lib_test_check_c_alias(cbrtf, f);
    asc_stl_lib_test_check_c_alias(cbrtl, l);
    asc_stl_lib_test_check_c_alias(logf, f);
    asc_stl_lib_test_check_c_alias(logl, l);
    asc_stl_lib_test_check_c_alias(log10f, f);
    asc_stl_lib_test_check_c_alias(log10l, l);
    asc_stl_lib_test_check_c_alias(log2f, f);
    asc_stl_lib_test_check_c_alias(log2l, l);
    asc_stl_lib_test_check_c_alias(log1pf, f);
    asc_stl_lib_test_check_c_alias(log1pl, l);
    asc_stl_lib_test_check_c_alias(logbf, f);
    asc_stl_lib_test_check_c_alias(logbl, l);
    asc_stl_lib_test_check_c_alias(ceilf, f);
    asc_stl_lib_test_check_c_alias(ceill, l);
    asc_stl_lib_test_check_c_alias(floorf, f);
    asc_stl_lib_test_check_c_alias(floorl, l);
    asc_stl_lib_test_check_c_alias(truncf, f);
    asc_stl_lib_test_check_c_alias(truncl, l);
    asc_stl_lib_test_check_c_alias(roundf, f);
    asc_stl_lib_test_check_c_alias(roundl, l);
    asc_stl_lib_test_check_c_alias(rintf, f);
    asc_stl_lib_test_check_c_alias(rintl, l);
    asc_stl_lib_test_check_c_alias(nearbyintf, f);
    asc_stl_lib_test_check_c_alias(nearbyintl, l);
    asc_stl_lib_test_check_c_alias(fdimf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(fdiml, l, 2.0L);
    asc_stl_lib_test_check_c_alias(powf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(powl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(hypotf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(hypotl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(atan2f, f, 2.0F);
    asc_stl_lib_test_check_c_alias(atan2l, l, 2.0L);
    asc_stl_lib_test_check_c_alias(fmaxf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(fmaxl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(fminf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(fminl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(fmodf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(fmodl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(remainderf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(remainderl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(copysignf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(copysignl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(nextafterf, f, 2.0F);
    asc_stl_lib_test_check_c_alias(nextafterl, l, 2.0L);
    asc_stl_lib_test_check_c_alias(fmaf, f, f, f);
    asc_stl_lib_test_check_c_alias(fmal, l, l, l);
    asc_stl_lib_test_check_c_alias(scalbnf, f, -3);
    asc_stl_lib_test_check_c_alias(scalbnl, l, -3);
    asc_stl_lib_test_check_c_alias(scalblnf, f, -3L);
    asc_stl_lib_test_check_c_alias(scalblnl, l, -3L);
    asc_stl_lib_test_check_c_alias(ldexpf, f, -3);
    asc_stl_lib_test_check_c_alias(ldexpl, l, -3);
    asc_stl_lib_test_check_c_alias(ilogbf, f);
    asc_stl_lib_test_check_c_alias(ilogbl, l);
    asc_stl_lib_test_check_c_alias(lroundf, f);
    asc_stl_lib_test_check_c_alias(lroundl, l);
    asc_stl_lib_test_check_c_alias(llroundf, f);
    asc_stl_lib_test_check_c_alias(llroundl, l);
    asc_stl_lib_test_check_c_alias(lrintf, f);
    asc_stl_lib_test_check_c_alias(lrintl, l);
    asc_stl_lib_test_check_c_alias(llrintf, f);
    asc_stl_lib_test_check_c_alias(llrintl, l);
    int a = 0, b = 0;
    asc_stl_lib_test_check_value("frexpf", asc::std::frexpf(f, &a), ::frexpf(f, &b));
    asc_stl_lib_test_check_value("frexpf exponent", a, b);
    asc_stl_lib_test_check_value("frexpl", asc::std::frexpl(l, &a), ::frexpl(l, &b));
    asc_stl_lib_test_check_value("frexpl exponent", a, b);
    asc_stl_lib_test_check_c_alias(nexttowardf, f, -0.125L);
    asc_stl_lib_test_check_c_alias(nexttowardl, l, -0.125L);
    return true;
}

bool special_functions()
{
    const float nan = std::numeric_limits<float>::quiet_NaN();
    if (!std::isnan(asc::std::nanf("")))
        return false;
    asc_stl_lib_test_check_math(isunordered, nan, 1.0F);
    asc_stl_lib_test_check_math(islessgreater, nan, 1.0F);
    asc_stl_lib_test_check_math(isgreater, 2.0F, 1.0F);
    asc_stl_lib_test_check_math(isgreaterequal, -0.0F, 0.0F);
    asc_stl_lib_test_check_math(isless, -2.0F, -1.0F);
    asc_stl_lib_test_check_math(islessequal, 0.0F, -0.0F);
    asc_stl_lib_test_check_math(fma, 1, -0.75L, 2.25);
    asc_stl_lib_test_check_math(pow, -2, 4.0);
    asc_stl_lib_test_check_math(hypot, 3, 4.0);
    asc_stl_lib_test_check_math(fdim, -1, 2.0);
    asc_stl_lib_test_check_math(fmax, -1.5F, 2.0);
    asc_stl_lib_test_check_math(fmin, 3.0, -0.25L);
    asc_stl_lib_test_check_math(atan2, -2, 4.0);
    asc_stl_lib_test_check_math(fmod, 7, 2.0);
    asc_stl_lib_test_check_math(remainder, 7, 2.0);
    asc_stl_lib_test_check_math(nextafter, -1, 2.0);
    asc_stl_lib_test_check_math(abs, -0.0F);
    asc_stl_lib_test_check_math(abs, -0.25);
    asc_stl_lib_test_check_math(abs, -0.25L);
    asc_stl_lib_test_check_math(nexttoward, 0.0F, -0.0L);
    asc_stl_lib_test_check_math(nexttoward, 1.0, 2.0L);
    asc_stl_lib_test_check_math(nexttoward, 1.0L, 0.0L);
    asc_stl_lib_test_check_value("lerp", asc::std::lerp(-4.0F, 4.0F, 0.25F), -2.0F);
    asc_stl_lib_test_check_value(
        "fused cancellation", asc::std::fma(0x1.000002p0F, 0x1.fffffep-1F, -1.F), 0x1.fffffcp-25F);
    asc_stl_lib_test_check_value("hypot3", asc::std::hypot(2, 3.0, 6.F), 7.0);
    asc_stl_lib_test_check_value("hypot3f", asc::std::hypotf(2.F, 3.F, 6.F), 7.F);
    asc_stl_lib_test_check_value("hypot3l", asc::std::hypotl(2.L, 3.L, 6.L), 7.L);
    float integer = 0;
    asc_stl_lib_test_check_value("modf", asc::std::modf(-2.5F, &integer), -0.5F);
    asc_stl_lib_test_check_value("modf integer", integer, -2.0F);
    asc_stl_lib_test_check_value("modff", asc::std::modff(3.25F, &integer), 0.25F);
    asc_stl_lib_test_check_value("modff integer", integer, 3.0F);
    int quotient = 0;
    asc_stl_lib_test_check_value("remquo", asc::std::remquo(7.0F, 2.0F, &quotient), -1.0F);
    asc_stl_lib_test_check_value("remquo quotient", quotient & 7, 4);
    asc_stl_lib_test_check_value("remquof", asc::std::remquof(-7.0F, 2.0F, &quotient), 1.0F);
    asc_stl_lib_test_check_value("remquof quotient", quotient < 0 && ((-quotient & 7) == 4), true);
    return true;
}

bool remquo_differential()
{
    unsigned state = 0x07e156a7U;
    const auto next = [&]() {
        state = state * 1664525U + 1013904223U;
        return asc::std::bit_cast<float>(state);
    };
    for (unsigned i = 0; i < 65536; ++i) {
        const float x = next();
        const float y = next();
        int expected_quotient = 0, quotient = 0;
        const float expected = std::remquo(x, y, &expected_quotient);
        const float actual = asc::std::__cmath_backend::__remquo_binary32(x, y, &quotient);
        if (std::isnan(expected)) {
            if (!std::isnan(actual))
                return false;
        } else {
            if (asc::std::bit_cast<unsigned>(actual) != asc::std::bit_cast<unsigned>(expected) ||
                quotient != expected_quotient % 8)
                return false;
        }
    }
    return true;
}

template <class T>
bool test_inputs()
{
    const T values[] = {T(-3.25), T(-1), T(-0.0), T(0), T(0.25), T(1), T(1.5), std::numeric_limits<T>::infinity(),
        std::numeric_limits<T>::quiet_NaN()};
    for (T value : values) {
        if (!scalar_overloads(value))
            return false;
    }
    return true;
}

int main()
{
    asc_stl_test_cmath::math_outputs workspace{};
    return test_inputs<float>() && test_inputs<double>() && test_inputs<long double>() && scalar_overloads(1) &&
            suffixed_functions(-0.5F, 0.75L) && special_functions() && remquo_differential() &&
            asc_stl_test_cmath::check(7, &workspace) == 0 ?
        0 :
        1;
}
