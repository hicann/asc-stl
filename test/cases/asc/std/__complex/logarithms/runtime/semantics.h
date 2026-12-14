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

#include <asc/std/__bit/countl.h>
#include <asc/std/__bit/countr.h>
#include <asc/std/__bit/has_single_bit.h>
#include <asc/std/__bit/integral.h>
#include <asc/std/__bit/popcount.h>
#include <asc/std/__bit/rotate.h>
#include <asc/std/__complex/exponential_functions.h>
#include <asc/std/__complex/inverse_hyperbolic_functions.h>
#include <asc/std/__complex/inverse_trigonometric_functions.h>
#include <asc/std/__complex/roots.h>
#include <asc/std/__complex/trigonometric_functions.h>

namespace asc_stl_b015_runtime {
CANN_ASC_STL_API int evaluate_bit() noexcept
{
    int failures = asc::std::bit_ceil(11U) != 16U;
    failures += asc::std::bit_floor(11U) != 8U;
    failures += asc::std::bit_width(8U) != 4;
    failures += asc::std::countl_zero(0U) != 32;
    failures += asc::std::countr_zero(0U) != 32;
    failures += asc::std::popcount(0xffffffffU) != 32;
    failures += !asc::std::has_single_bit(8U) || asc::std::has_single_bit(7U);
    failures += asc::std::rotl(1U, 1) != 2U || asc::std::rotr(2U, 1) != 1U;
    return failures;
}

CANN_ASC_STL_API void evaluate(__INT32_TYPE__* output)
{
    int failures = evaluate_bit();
#if !CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
    const asc::std::complex<float> value(1.0F, 0.5F);
    const auto round_trip = asc::std::exp(asc::std::log(value));
    failures += __builtin_fabsf(round_trip.real() - value.real()) > 0.001F;
    failures += __builtin_fabsf(round_trip.imag() - value.imag()) > 0.001F;
    // The divisor ratio rounds to zero, but neither quotient component does.
    using C = asc::std::complex<float>;
    volatile float input = 0x1p125F;
    const float numerator = input;
    const auto real_dominant = C(0, numerator) / C(0x1p60F, 0x1p-90F);
    failures += real_dominant.real() != 0x1p-85F || real_dominant.imag() != 0x1p65F;
    const auto imag_dominant = C(numerator, 0) / C(-0x1p-90F, 0x1p60F);
    failures += imag_dominant.real() != -0x1p-85F || imag_dominant.imag() != -0x1p65F;
    const auto square = asc::std::sqrt(value * value);
    failures += __builtin_fabsf(square.real() - value.real()) > 0.001F;
    failures += asc::std::sin(value).real() != asc::std::sin(value).real();
    failures += asc::std::asinh(value).real() != asc::std::asinh(value).real();
    // sin(4) is negative, so both limiting zero components must be negative.
    volatile float runtime_angle = 2.0F;
    const float angle = runtime_angle;
    const float infinity = asc::std::numeric_limits<float>::infinity();
    const auto hyperbolic = asc::std::tanh(asc::std::complex<float>(infinity, angle));
    failures += hyperbolic.real() != 1.0F || hyperbolic.imag() != 0.0F || !asc::std::signbit(hyperbolic.imag());
    const auto tangent = asc::std::tan(asc::std::complex<float>(angle, -infinity));
    failures += tangent.imag() != -1.0F || tangent.real() != 0.0F || !asc::std::signbit(tangent.real());
    failures += asc::std::asin(value).real() != asc::std::asin(value).real();
#endif
    output[0] = failures;
}
}  // namespace asc_stl_b015_runtime
