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

#if !defined(FP_INFINITE) || !defined(FP_NAN) || !defined(FP_NORMAL) || !defined(FP_SUBNORMAL) || !defined(FP_ZERO)
#error "<asc/std/cmath> must expose the floating-point classifications"
#endif

#include <cmath>
#include <limits>
#include <type_traits>

#include "relation_checks.h"

namespace {

namespace ast = asc::std;

template <class T>
bool agrees(T actual, T expected)
{
    if (std::isnan(expected)) {
        return std::isnan(actual);
    }
    if (!std::isfinite(expected) || expected == T{0}) {
        return actual == expected;
    }
    const auto tolerance = T{16} * std::numeric_limits<T>::epsilon() * std::fabs(expected);
    return std::fabs(actual - expected) <= tolerance;
}

static_assert(std::is_same_v<ast::float_t, ::float_t>);
static_assert(std::is_same_v<ast::double_t, ::double_t>);
static_assert(FP_LLOGB0 == std::numeric_limits<long>::min() || FP_LLOGB0 == std::numeric_limits<long>::max());
static_assert(FP_LLOGBNAN == std::numeric_limits<long>::min() || FP_LLOGBNAN == std::numeric_limits<long>::max());

template <class T, class = void>
inline constexpr bool accepts_relation = false;

template <class T>
inline constexpr bool accepts_relation<T, std::void_t<decltype(ast::isless(T{}, 1.0))>> = true;

static_assert(!accepts_relation<int*>);
static_assert(std::is_same_v<decltype(ast::isless(1.0F, 1.0)), bool>);
static_assert(noexcept(ast::isgreaterequal(1, 1.0)));
static_assert(std::is_same_v<decltype(static_cast<bool (*)(float, float) noexcept>(ast::isgreater)),
    bool (*)(float, float) noexcept>);

static_assert(std::is_same_v<decltype(ast::lerp(1.0F, 2.0F, 0.5F)), float>);
static_assert(std::is_same_v<decltype(ast::lerp(1.0, 2.0, 0.5)), double>);
static_assert(std::is_same_v<decltype(ast::lerp(1, 2.0F, 0.5F)), double>);
static_assert(std::is_same_v<decltype(ast::remquo(1, 2.0F, nullptr)), double>);
static_assert(std::is_same_v<decltype(ast::remquo(1.0, 2.0, nullptr)), double>);
static_assert(noexcept(ast::lerp(1.0, 2, 0.5F)) && noexcept(ast::remquo(1.0F, 2, nullptr)));
static_assert(ast::lerp(1.0F, 3.0F, 0.5F) == 2.0F);
static_assert(ast::lerp(1, 1.0 + 0x1p-37, 0.5F) == 1.0 + 0x1p-38);
static_assert(ast::lerp(16777217, 16777219, 0.5F) == 16777218.0);
static_assert(ast::lerp(0.0, 3.0, 2.0) == 6.0);
#if asc_stl_lib_detail_has_long_double()
static_assert(std::is_same_v<decltype(ast::lerp(1, 2.0F, 0.5L)), long double>);
static_assert(std::is_same_v<decltype(ast::remquo(1.0L, 2, nullptr)), long double>);
static_assert(ast::lerp(1.0L, 1.0L + 0x1p-60L, 1.0L) == 1.0L + 0x1p-60L);
#endif

template <class T>
bool check_wide_math()
{
    const T max = std::numeric_limits<T>::max();
    if (ast::lerp(-max, max, T{0.5}) != 0 || ast::lerp(max, T{1}, T{0}) != max || ast::lerp(max, T{1}, T{1}) != 1 ||
        !std::signbit(ast::lerp(-T{0}, -T{0}, T{0.5})))
        return false;

    int q = 0;
    // Check just the signed low three bits since the backend can write more.
    if (ast::remquo(T{-7}, T{2}, &q) != 1 || q >= 0 || ((-q) & 7) != 4 || ast::remquo(T{5}, T{-2}, &q) != 1 || q >= 0 ||
        ((-q) & 7) != 2)
        return false;
    const T zero = ast::remquo(T{-4}, T{2}, &q);
    if (zero != 0 || !std::signbit(zero) || !std::isnan(ast::remquo(T{1}, T{0}, &q)))
        return false;

    const T delta = std::numeric_limits<T>::epsilon();
    return ast::remquo(T{1} + delta, T{1}, &q) == delta && q == 1 && ast::remquo(16777217, 2.0F, &q) == 1;
}

bool check_classification()
{
    const auto next = std::nextafter(1.0L, 2.0L);
    if (!asc_stl_test_cmath::check_relations(1U) || asc_stl_test_cmath::relation_mask(1.0, next) != 28 ||
        asc_stl_test_cmath::relation_mask(next, 1.0) != 19) {
        return false;
    }
    const float infinity = INFINITY;
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float values[] = {
        -infinity, -2.5F, -0.0F, 0.0F, std::numeric_limits<float>::denorm_min(), 1.25F, infinity, nan};
    const int classes[] = {FP_INFINITE, FP_NORMAL, FP_ZERO, FP_ZERO, FP_SUBNORMAL, FP_NORMAL, FP_INFINITE, FP_NAN};
    for (unsigned i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        const auto x = values[i];
        if (ast::fpclassify(x) != classes[i] || std::fpclassify(x) != classes[i] || ast::isinf(x) != std::isinf(x)) {
            return false;
        }
        for (auto y : values) {
            if (ast::isgreater(x, y) != std::isgreater(x, y) ||
                ast::isgreaterequal(x, y) != std::isgreaterequal(x, y) || ast::isless(x, y) != std::isless(x, y) ||
                ast::islessequal(x, y) != std::islessequal(x, y) ||
                ast::islessgreater(x, y) != std::islessgreater(x, y) ||
                ast::isunordered(x, y) != std::isunordered(x, y)) {
                return false;
            }
        }
    }
    return std::isnan(ast::nanf("")) && std::isnan(ast::nanf("19")) && ast::ilogb(0.0) == FP_ILOGB0 &&
        ast::ilogbf(std::numeric_limits<float>::quiet_NaN()) == FP_ILOGBNAN;
}

bool check_exponents()
{
    const double values[] = {-10.0, -0.25, -0.0, 0.0, 0.0000001, 0.5, 2.0, 20.0};
    const int shifts[] = {-20, -1, 0, 1, 20};
    for (double value : values) {
        const auto x = static_cast<float>(value);
        int asc_exponent = 42;
        int host_exponent = 42;
        if (ast::frexp(value, &asc_exponent) != std::frexp(value, &host_exponent) || asc_exponent != host_exponent) {
            return false;
        }
        if (ast::frexpf(x, &asc_exponent) != std::frexp(x, &host_exponent) || asc_exponent != host_exponent) {
            return false;
        }
        float asc_integral = 3;
        float host_integral = 7;
        if (ast::modf(x, &asc_integral) != std::modf(x, &host_integral) || asc_integral != host_integral) {
            return false;
        }
        float asc_integral_f = 3;
        float host_integral_f = 7;
        if (ast::modff(x, &asc_integral_f) != std::modf(x, &host_integral_f) || asc_integral_f != host_integral_f) {
            return false;
        }
        if (ast::ilogb(value) != std::ilogb(value) || ast::ilogbf(x) != std::ilogb(x) ||
            ast::logb(value) != std::logb(value) || ast::logbf(x) != std::logb(x)) {
            return false;
        }
        for (int k : shifts) {
            if (ast::ldexp(value, k) != std::ldexp(value, k) || ast::ldexpf(x, k) != std::ldexp(x, k) ||
                ast::scalbn(value, k) != std::scalbn(value, k) || ast::scalbnf(x, k) != std::scalbn(x, k) ||
                ast::scalbln(value, k) != std::scalbln(value, k) || ast::scalblnf(x, k) != std::scalbln(x, k)) {
                return false;
            }
        }
    }
    return true;
}

bool check_transcendentals()
{
    const double values[] = {-8.0, -1.25, -0.0, 0.0, 1e-10, 0.25, 1.0, 3.0, 64.0};
    for (double value : values) {
        const auto x = static_cast<float>(value);
        if (!agrees(ast::erf(value), std::erf(value)) || !agrees(ast::erff(x), std::erf(x)) ||
            !agrees(ast::erfc(value), std::erfc(value)) || !agrees(ast::erfcf(x), std::erfc(x)) ||
            !agrees(ast::exp(value), std::exp(value)) || !agrees(ast::expf(x), std::exp(x)) ||
            !agrees(ast::exp2(value), std::exp2(value)) || !agrees(ast::exp2f(x), std::exp2(x)) ||
            !agrees(ast::expm1(value), std::expm1(value)) || !agrees(ast::expm1f(x), std::expm1(x)) ||
            !agrees(ast::log(value), std::log(value)) || !agrees(ast::logf(x), std::log(x)) ||
            !agrees(ast::log10(value), std::log10(value)) || !agrees(ast::log10f(x), std::log10(x)) ||
            !agrees(ast::log1p(value), std::log1p(value)) || !agrees(ast::log1pf(x), std::log1p(x)) ||
            !agrees(ast::log2(value), std::log2(value)) || !agrees(ast::log2f(x), std::log2(x))) {
            return false;
        }
    }
    return agrees(ast::acos(-1.0), std::acos(-1.0)) && agrees(ast::acos(0), std::acos(0)) &&
        agrees(ast::acos(1.0), 0.0) && std::isnan(ast::acos(2.0));
}

bool check_binary_functions()
{
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float values[] = {-7.5F, -0.0F, 0.0F, 0.25F, 16.0F, nan};
    for (float x : values) {
        if (!agrees(ast::fabsf(x), std::fabs(x))) {
            return false;
        }
        for (float y : values) {
            const auto dx = static_cast<double>(x);
            const auto dy = static_cast<double>(y);
            if (!agrees(ast::fdim(dx, dy), std::fdim(dx, dy)) || !agrees(ast::fdimf(x, y), std::fdim(x, y)) ||
                !agrees(ast::fmax(dx, dy), std::fmax(dx, dy)) || !agrees(ast::fmaxf(x, y), std::fmax(x, y)) ||
                !agrees(ast::fmin(dx, dy), std::fmin(dx, dy)) || !agrees(ast::fminf(x, y), std::fmin(x, y)) ||
                !agrees(ast::fmodf(x, y), std::fmod(x, y)) || !agrees(ast::hypotf(x, y), std::hypot(x, y)) ||
                !agrees(ast::powf(x, y), std::pow(x, y)) || !agrees(ast::copysignf(x, y), std::copysign(x, y)) ||
                std::signbit(ast::copysignf(x, y)) != std::signbit(y)) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace

int main()
{
    if (!check_classification()) {
        return 1;
    }
    if (!check_exponents()) {
        return 2;
    }
    if (!check_transcendentals()) {
        return 3;
    }
    if (!check_binary_functions())
        return 4;
#if asc_stl_lib_detail_has_long_double()
    if (!check_wide_math<long double>())
        return 5;
#endif
    return check_wide_math<double>() ? 0 : 6;
}
