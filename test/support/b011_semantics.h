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

#ifndef asc_stl_lib_guard_test_support_b011_semantics_h
#define asc_stl_lib_guard_test_support_b011_semantics_h

#include <asc/__execution/status.h>
#include <asc/memory>
#include <asc/std/__algorithm/comp_ref_type.h>
#include <asc/std/__algorithm/find_first_of.h>
#include <asc/std/__algorithm/iter_swap.h>
#include <asc/std/__cmath/fma.h>
#include <asc/std/__cmath/gamma.h>
#include <asc/std/__cmath/hyperbolic_functions.h>
#include <asc/std/__cmath/inverse_hyperbolic_functions.h>
#include <asc/std/__cmath/inverse_trigonometric_functions.h>
#include <asc/std/__cmath/remainder.h>
#include <asc/std/__cmath/roots.h>
#include <asc/std/__cmath/rounding_functions.h>
#include <asc/std/__cmath/trigonometric_functions.h>
#include <asc/std/__floating_point/arithmetic.h>
#include <asc/std/__floating_point/cast.h>
#include <asc/std/__floating_point/constants.h>
#include <asc/std/__floating_point/conversion_rank_order.h>
#include <asc/std/__floating_point/decompose.h>
#include <asc/std/__floating_point/mask.h>
#include <asc/std/__floating_point/native_type.h>
#include <asc/std/__floating_point/overflow_handler.h>
#include <asc/std/__iterator/size.h>
#include <asc/std/__ranges/enable_view.h>
#include <asc/std/__type_traits/is_same.h>

#include "numeric_math_review_semantics.h"

namespace asc_stl_b011_test {

struct compare {
    asc_stl_lib_api constexpr bool operator()(int left, int right) const noexcept
    {
        return left == right;
    }
};
struct view : asc::std::ranges::view_base {};
struct interface_view : asc::std::ranges::view_interface<interface_view> {
    int values[3] = {4, 6, 8};
    asc_stl_lib_api constexpr int* begin() noexcept
    {
        return values;
    }
    asc_stl_lib_api constexpr const int* begin() const noexcept
    {
        return values;
    }
    asc_stl_lib_api constexpr int* end() noexcept
    {
        return values + 3;
    }
    asc_stl_lib_api constexpr const int* end() const noexcept
    {
        return values + 3;
    }
};

static_assert(asc::std::ranges::enable_view<view>);
static_assert(asc::std::ranges::enable_view<interface_view>);
static_assert(!asc::std::ranges::enable_view<int>);
#if asc_stl_lib_detail_assertions_enabled
static_assert(asc::std::is_same_v<asc::std::__comp_ref_type<compare>, asc::std::__debug_less<compare>>);
#else
static_assert(asc::std::is_same_v<asc::std::__comp_ref_type<compare>, compare&>);
#endif
static_assert(asc::std::size("abc") == 4);
static_assert(asc::std::ssize("abc") == 4);
static_assert(asc::std::__fp_sign_mask_of_v<float> == 0x80000000U);
static_assert(asc::std::__fp_exp_mask_of_v<float> == 0x7F800000U);
static_assert(asc::std::__fp_get_exp(1.0F) == 0);
static_assert(asc::std::__fp_set_exp(1.0F, 2) == 4.0F);
static_assert(asc::std::__fp_neg(2.0F) == -2.0F);
static_assert(asc::std::__fp_cast<double>(2.0F) == 2.0);
static_assert(asc::std::__fp_has_native_type_v<asc::std::__fp_format::__binary32>);
static_assert(asc::std::__fp_conv_rank_order_v<float, double> == asc::std::__fp_conv_rank_order::__less);
static_assert(asc::std::__fp_is_implicit_conversion_v<float, double>);
static_assert(asc::std::__fp_is_explicit_conversion_v<double, float>);
#if asc_stl_lib_detail_device_compilation()
static_assert(asc::std::is_same_v<decltype(asc::std::sin(1)), float>);  // Device: integers take the float overload
#else
static_assert(asc::std::is_same_v<decltype(asc::std::sin(1)), double>);  // Host: integer promotion matches the standard
#endif
static_assert(asc::std::is_same_v<decltype(asc::std::fma(1, 2.0F, 3.0F)), float>);
static_assert(asc::std::is_same_v<decltype(asc::std::atan2(1.0F, 2.0F)), float>);
static_assert(asc::std::is_same_v<decltype(asc::std::remquo(1.0F, 2.0F, static_cast<int*>(nullptr))), float>);
#if asc_stl_lib_detail_has_long_double()
static_assert(asc::std::is_same_v<decltype(asc::std::remquo(1.0L, 2.0L, static_cast<int*>(nullptr))), long double>);
#endif
static_assert(asc::std::is_same_v<decltype(asc::std::lrint(1.0F)), long>);
static_assert(asc::std::is_same_v<decltype(asc::std::llround(1.0)), long long>);
static_assert(asc::std::__fp_max<float>() > 3.0e38F);
static_assert(asc::std::__fp_min<float>() > 0.0F);
static_assert(asc::std::__fp_lowest<float>() < -3.0e38F);
static_assert(
    asc::std::__fp_overflow_handler<asc::std::__fp_overflow_handler_kind::__sat_finite>::__handle_overflow<float>() ==
    asc::std::__fp_max<float>());
static_assert(asc::memory_space_of_v<asc::gm_span<int>> == asc::memory_space::global);
static_assert(asc::aligned_size(17U, 8U) == 24U);
static_assert(asc::is_aligned(24U, 8U));

asc_stl_lib_api constexpr int evaluate_constexpr() noexcept
{
    int values[] = {7, 3, 9, 5};
    int sought[] = {2, 5};
    auto found = asc::std::find_first_of(values, values + 4, sought, sought + 2, compare{});
    asc::std::iter_swap(values, values + 1);
    interface_view range{};
    const interface_view& const_range = range;
    const bool interface_ok = !range.empty() && range.data() == range.begin() && range.size() == 3 &&
        range.front() == 4 && range.back() == 8 && range[1] == 6 && !const_range.empty() &&
        const_range.data() == const_range.begin() && const_range.size() == 3 && const_range.front() == 4 &&
        const_range.back() == 8 && const_range[1] == 6;
    return found == values + 3 && values[0] == 3 && values[1] == 7 && interface_ok ? 0 : 1;
}

static_assert(evaluate_constexpr() == 0);

#if !asc_stl_lib_detail_simd_compilation()
asc_stl_lib_api unsigned evaluate_storage_bits() noexcept
{
    alignas(16) unsigned char storage[64] = {};
    asc::monotonic_arena arena(storage, sizeof(storage));
    asc::arena_allocator<int> allocator(arena);
    int* allocated = allocator.allocate(4);
    const auto first_used = arena.used();
    const bool arena_ok = allocated != nullptr && asc::is_aligned(allocated, alignof(int)) && first_used >= 16 &&
        arena.remaining() + first_used == arena.capacity();
    asc::gm_span<int> span(allocated, 4);
    if (allocated != nullptr) {
        span[0] = 11;
        span[1] = 13;
    }
    const bool alias_ok = span.data() == allocated && span.size() == 4 && span.first(2)[1] == 13 &&
        span.subspan(1, 2).data() == allocated + 1;
    asc::temporary_storage_ref temporary(storage, sizeof(storage), asc::memory_space::local);
    const bool storage_ok = temporary.data() == storage && temporary.size_bytes() == sizeof(storage) &&
        temporary.space() == asc::memory_space::local;
    arena.reset();
    const bool lifecycle_ok = arena.used() == 0 && allocator == asc::arena_allocator<int>(arena);
    unsigned failures = 0;
    failures |= arena_ok ? 0U : 2U;
    failures |= alias_ok ? 0U : 4U;
    failures |= storage_ok ? 0U : 8U;
    failures |= lifecycle_ok ? 0U : 16U;
    return failures;
}

asc_stl_lib_api bool evaluate_quadrants() noexcept
{
    volatile unsigned coordinate_bits = 1U;
    const float coordinate = asc::std::__fp_from_storage<float>(static_cast<unsigned>(coordinate_bits));
    const float angle = asc::std::atan2(coordinate, -0x1p-148F);
    const float angle_f = asc::std::atan2f(-0x1p-148F, coordinate);
    const bool quadrant_ok = angle > 2.67794F && angle < 2.67795F && angle_f > -1.10715F && angle_f < -1.10714F;
    const float steep = asc::std::atan2(0x1.16c2p-133F, coordinate);
    const float reflected = asc::std::atan2f(-0x1.16c2p-133F, -coordinate);
    const bool steep_ok =
        steep > 1.5707814F && steep < 1.5707832F && reflected > -1.5708113F && reflected < -1.5708094F;
    return quadrant_ok && steep_ok;
}

asc_stl_lib_api bool evaluate_integer_rounding() noexcept
{
    return asc::std::llrint(2.0F) == 2LL && asc::std::llrintf(2.0F) == 2LL && asc::std::lround(2.5F) == 3L &&
        asc::std::lroundf(2.5F) == 3L && asc::std::llround(2.5F) == 3LL && asc::std::llroundf(2.5F) == 3LL;
    return true;
}

asc_stl_lib_api unsigned evaluate_trigonometry_bits(bool quadrants_ok) noexcept
{
    unsigned failures = 0;
    const bool trig_ok = quadrants_ok && asc::std::sin(0.0F) == 0.0F && asc::std::sinf(0.0F) == 0.0F &&
        asc::std::cos(0.0F) == 1.0F && asc::std::cosf(0.0F) == 1.0F && asc::std::tan(0.0F) == 0.0F &&
        asc::std::tanf(0.0F) == 0.0F && asc::std::asin(0.0F) == 0.0F && asc::std::asinf(0.0F) == 0.0F &&
        asc::std::acos(1.0F) == 0.0F && asc::std::acosf(1.0F) == 0.0F && asc::std::atan(0.0F) == 0.0F &&
        asc::std::atanf(0.0F) == 0.0F && asc::std::atan2(0.0F, 1.0F) == 0.0F && asc::std::atan2f(0.0F, 1.0F) == 0.0F;
    failures |= trig_ok ? 0U : 32U;
    return failures;
}

asc_stl_lib_api unsigned evaluate_hyperbolic_bits() noexcept
{
    unsigned failures = 0;
    const bool hyperbolic_ok = asc::std::sinh(0.0F) == 0.0F && asc::std::sinhf(0.0F) == 0.0F &&
        asc::std::cosh(0.0F) == 1.0F && asc::std::coshf(0.0F) == 1.0F && asc::std::tanh(0.0F) == 0.0F &&
        asc::std::tanhf(0.0F) == 0.0F && asc::std::asinh(0.0F) == 0.0F && asc::std::asinhf(0.0F) == 0.0F &&
        asc::std::acosh(1.0F) == 0.0F && asc::std::acoshf(1.0F) == 0.0F && asc::std::atanh(0.0F) == 0.0F &&
        asc::std::atanhf(0.0F) == 0.0F;
    failures |= hyperbolic_ok ? 0U : 64U;
    return failures;
}

asc_stl_lib_api unsigned evaluate_roots_bits() noexcept
{
    unsigned failures = 0;
    volatile unsigned tiny_bits = 2U;
    const float tiny = asc::std::__fp_from_storage<float>(static_cast<unsigned>(tiny_bits));
    const bool tiny_ok = asc::std::sqrt(tiny) == 0x1p-74F && asc::std::sqrtf(tiny) == 0x1p-74F;
    const bool roots_gamma_ok = tiny_ok && asc::std::sqrt(9.0F) == 3.0F && asc::std::sqrtf(9.0F) == 3.0F &&
        asc::std::cbrt(8.0F) == 2.0F && asc::std::cbrtf(8.0F) == 2.0F && asc::std::tgamma(1.0F) == 1.0F &&
        asc::std::tgammaf(1.0F) == 1.0F && asc::std::lgamma(1.0F) == 0.0F && asc::std::lgammaf(1.0F) == 0.0F;
    failures |= roots_gamma_ok ? 0U : 128U;
    return failures;
}

asc_stl_lib_api unsigned evaluate_remainder_bits() noexcept
{
    unsigned failures = 0;
    int quotient = 0;
    const bool remainder_ok = asc::std::remainder(5.0F, 2.0F) == 1.0F && asc::std::remainderf(5.0F, 2.0F) == 1.0F &&
        asc::std::remquo(5.0F, 2.0F, &quotient) == 1.0F && asc::std::remquof(5.0F, 2.0F, &quotient) == 1.0F &&
        asc::std::nextafter(0.0F, 1.0F) > 0.0F && asc::std::nextafterf(0.0F, 1.0F) > 0.0F;
    failures |= remainder_ok ? 0U : 256U;
    return failures;
}

asc_stl_lib_api unsigned evaluate_rounding_bits() noexcept
{
    unsigned failures = 0;
    const bool rounding_ok = asc::std::floor(2.75F) == 2.0F && asc::std::floorf(2.75F) == 2.0F &&
        asc::std::ceil(2.25F) == 3.0F && asc::std::ceilf(2.25F) == 3.0F && asc::std::trunc(-2.75F) == -2.0F &&
        asc::std::truncf(-2.75F) == -2.0F && asc::std::round(2.5F) == 3.0F && asc::std::roundf(-2.5F) == -3.0F &&
        asc::std::rint(2.0F) == 2.0F && asc::std::rintf(2.0F) == 2.0F && asc::std::nearbyint(2.0F) == 2.0F &&
        asc::std::nearbyintf(2.0F) == 2.0F && asc::std::lrint(2.0F) == 2L && asc::std::lrintf(2.0F) == 2L &&
        evaluate_integer_rounding();
    failures |= rounding_ok ? 0U : 512U;
    return failures;
}

asc_stl_lib_api unsigned evaluate_signed_zero_bits() noexcept
{
    unsigned failures = 0;
    // Exercise nonzero inputs that round to zero, including the SIMT backend.
    volatile float runtime_fraction = -0.25F;
    const float fraction = runtime_fraction;
    constexpr unsigned negative_zero = 0x80000000U;
    const bool round_signed_zero_ok = asc::std::__fp_get_storage(asc::std::round(-0.0F)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::round(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::roundf(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::ceil(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::ceilf(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::trunc(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::truncf(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::rint(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::rintf(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::nearbyint(fraction)) == negative_zero &&
        asc::std::__fp_get_storage(asc::std::nearbyintf(fraction)) == negative_zero;
    const bool floor_signed_zero_ok = asc::std::__fp_get_storage(asc::std::floor(-0.0F)) == 0x80000000U;
    const bool precision_ok = asc::std::fma(2.0F, 3.0F, 1.0F) == 7.0F && asc::std::fmaf(2.0F, 3.0F, 1.0F) == 7.0F;
    failures |= round_signed_zero_ok ? 0U : 8192U;
    failures |= floor_signed_zero_ok ? 0U : 16384U;
    failures |= precision_ok ? 0U : 32768U;
    return failures;
}

#endif

asc_stl_lib_api unsigned evaluate_runtime_failures() noexcept
{
#if !asc_stl_lib_detail_simd_compilation()
    const unsigned storage_bits = evaluate_storage_bits();
    const float nan = asc::std::__fp_nan<float>();
    const float infinity = asc::std::__fp_inf<float>();
    const float sin_nan = asc::std::sin(nan);
    const float sqrt_nan = asc::std::sqrt(-1.0F);
    const bool quadrants_ok = evaluate_quadrants();
    const unsigned trigonometry_bits = evaluate_trigonometry_bits(quadrants_ok);
    const unsigned hyperbolic_bits = evaluate_hyperbolic_bits();
    const unsigned roots_bits = evaluate_roots_bits();
    const unsigned remainder_bits = evaluate_remainder_bits();
    const unsigned rounding_bits = evaluate_rounding_bits();
    const bool sin_nan_ok = sin_nan != sin_nan;
    const bool sqrt_nan_ok = sqrt_nan != sqrt_nan;
    const bool sqrt_infinity_ok = asc::std::sqrt(infinity) == infinity;
    const unsigned signed_zero_bits = evaluate_signed_zero_bits();
#endif
    const asc::execution_status backend(asc::execution_errc::backend_error, 17);
    const asc::execution_status timeout(asc::execution_errc::timeout, 17);
    const bool status_ok = asc::execution_status{}.success() && !backend.success() &&
        backend.code() == asc::execution_errc::backend_error && backend.native_code() == 17 &&
        timeout.code() == asc::execution_errc::timeout && timeout.native_code() == 0;
    unsigned failures = status_ok ? 0U : 131072U;
#if !asc_stl_lib_detail_simd_compilation()
    failures |= asc_stl_numeric_math_review::evaluate() == 0 ? 0U : 65536U;
#endif
    failures |= evaluate_constexpr() == 0 ? 0U : 1U;
#if !asc_stl_lib_detail_simd_compilation()
    failures |= storage_bits;
#endif
#if !asc_stl_lib_detail_simd_compilation()
    failures |= trigonometry_bits;
    failures |= hyperbolic_bits;
    failures |= roots_bits;
    failures |= remainder_bits;
    failures |= rounding_bits;
    failures |= sin_nan_ok ? 0U : 1024U;
    failures |= sqrt_nan_ok ? 0U : 2048U;
    failures |= sqrt_infinity_ok ? 0U : 4096U;
    failures |= signed_zero_bits;
#endif
    return failures;
}

asc_stl_lib_api int evaluate_runtime() noexcept
{
    return evaluate_runtime_failures() == 0 ? 0 : 1;
}

}  // namespace asc_stl_b011_test

#endif  // asc_stl_lib_guard_test_support_b011_semantics_h
