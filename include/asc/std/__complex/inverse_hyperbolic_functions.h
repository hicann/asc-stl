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

#ifndef asc_stl_lib_guard_std_detail_complex_inverse_hyperbolic_functions_h
#define asc_stl_lib_guard_std_detail_complex_inverse_hyperbolic_functions_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__cmath/abs.h>
#include <asc/std/__cmath/copysign.h>
#include <asc/std/__cmath/fma.h>
#include <asc/std/__cmath/inverse_trigonometric_functions.h>
#include <asc/std/__cmath/isfinite.h>
#include <asc/std/__cmath/isinf.h>
#include <asc/std/__cmath/isnan.h>
#include <asc/std/__cmath/logarithms.h>
#include <asc/std/__cmath/min_max.h>
#include <asc/std/__cmath/trigonometric_functions.h>
#include <asc/std/__complex/complex.h>
#include <asc/std/__complex/exponential_functions.h>
#include <asc/std/__complex/logarithms.h>
#include <asc/std/__complex/roots.h>
#include <asc/std/__floating_point/constants.h>
#include <asc/std/__floating_point/fp.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/cstdint>
#include <asc/std/limits>
#include <asc/std/numbers>

CANN_ASC_STL_BEGIN_NAMESPACE

// Specialization of 1/sqrt(x); the pure-SIMT math API exposes a native
// reciprocal sqrt, other spaces and precisions keep the mathematically
// equivalent division path.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API T __internal_rsqrt_inverse_hyperbloic(T value) noexcept
{
#if asc_stl_lib_detail_simt_compilation()
    if constexpr (is_same_v<T, float>) {
        return ::rsqrtf(value);
    }
#endif
    return T(1) / ::asc::std::sqrt(value);
}

template <class T>
struct alignas(2 * sizeof(T)) __asc_asinh_sqrt_return_hilo {
    T hi;
    T lo;
};

// An unsafe sqrt(hi + lo) extended precision sqrt: a Newton-Raphson
// refinement of an rsqrt seed over the double-double input, keeping both the
// high and the low result parts.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API __asc_asinh_sqrt_return_hilo<T> __internal_double_T_sqrt_unsafe(
    T hi, T lo) noexcept
{
    // rsqrt
    const T initial_guess = ::asc::std::__internal_rsqrt_inverse_hyperbloic<T>(hi);

    // Newton-Raphson, assume we have a reasonable rsqrt above and that we
    // don't need to update the first term (initial_guess).
    //     x_(n+1) = x_n - 0.5*x_n*((hi + lo)(x_n^2) - 1)

    // initial_guess^2:
    const T init_sq_hi = initial_guess * initial_guess;
    const T init_sq_lo = ::asc::std::fma(initial_guess, initial_guess, -init_sq_hi);

    // Times (hi + lo). We need to add the -1.0 here in an fma, or different
    // compilers (eg host vs device) optimize differently and give (sometimes
    // very) different results.
    const T hi_hi_hi = ::asc::std::fma(hi, init_sq_hi, T(-1.0));
    // Low part not needed for fp32/fp64, but might be if this is extended to
    // other types:
    // T hi_hi_lo = fma(hi, init_sq_hi, -hi_hi_hi);

    // Add all terms:
    const T full_term = hi_hi_hi + (::asc::std::fma(lo, init_sq_hi, hi * init_sq_lo) /*+ hi_hi_lo*/);

    const T correction_term = T(-0.5) * initial_guess * full_term;

    // rsqrt(hi + lo) is now estimated well by (initial_guess +
    // correction_term). Multiply everything by (hi + lo) to get sqrt(hi + lo):
    const T ans_hi_hi = hi * initial_guess;
    T ans_hi_lo = ::asc::std::fma(hi, initial_guess, -ans_hi_hi);

    // All terms needed, allow the compiler to pick which way to optimize this
    // to fma, same accuracy:
    ans_hi_lo += initial_guess * lo + correction_term * hi;

    return __asc_asinh_sqrt_return_hilo<T>{ans_hi_hi, ans_hi_lo};
}

// BiSheng 15 can stall in HiTPE instruction selection for asinh and acosh.
// In the affected pure SIMT pass, keep the extracted steps in the same
// optnone functions. Out-of-line calls here can give incorrect results
// even for ordinary inputs such as asinh(0.5 + i).
#if defined(__BISHENG_CCEC__) && __clang_major__ == 15 && asc_stl_lib_detail_compiler_pure_simt && \
    defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && !defined(asc_stl_lib_disable_bisheng_workaround)
#define asc_stl_lib_detail_inverse_hyperbolic_opt __attribute__((optnone))
#define asc_stl_lib_detail_inverse_hyperbolic_inline asc_stl_lib_detail_force_inline
#else
#define asc_stl_lib_detail_inverse_hyperbolic_opt
#define asc_stl_lib_detail_inverse_hyperbolic_inline
#endif

namespace __inverse_hyperbolic_detail {

// The C99 Annex G cases with an infinite component have a known magnitude
// and angle. Keep NaNs without an infinite component on the usual path
// except for the zero-component cases handled by the callers.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline complex<T>
__asinh_infinite(const complex<T>& value, T pi) noexcept
{
    if (::asc::std::isnan(value.imag())) {
        return value;
    }
    if (::asc::std::isnan(value.real())) {
        return complex<T>(value.imag(), ::asc::std::numeric_limits<T>::quiet_NaN());
    }
    T angle = T(0);
    if (::asc::std::isinf(value.imag())) {
        angle = ::asc::std::isinf(value.real()) ? T(0.25) * pi : T(0.5) * pi;
    }
    return complex<T>(::asc::std::copysign(::asc::std::numeric_limits<T>::infinity(), value.real()),
        ::asc::std::copysign(angle, value.imag()));
}

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline complex<T>
__acosh_infinite(const complex<T>& value, T pi) noexcept
{
    const T inf = ::asc::std::numeric_limits<T>::infinity();
    if (::asc::std::isnan(value.real())) {
        return complex<T>(inf, ::asc::std::numeric_limits<T>::quiet_NaN());
    }
    if (::asc::std::isnan(value.imag())) {
        return complex<T>(inf, value.imag());
    }
    T angle = T(0.5) * pi;
    if (::asc::std::isinf(value.real())) {
        if (::asc::std::isinf(value.imag())) {
            angle = value.real() == inf ? T(0.25) * pi : T(0.75) * pi;
        } else {
            angle = value.real() == inf ? T(0) : pi;
        }
    }
    return complex<T>(inf, ::asc::std::copysign(angle, value.imag()));
}

// The intermediate fourth powers must fit. Scale both components by the
// same power of two and restore its logarithm in the real part at the end.
template <class T>
struct __scaled_input {
    T real;
    T imag;
    T log_scale;
};

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline __scaled_input<T>
__scale_input(T realx, T imagx) noexcept
{
    using uint_t = __fp_storage_of_t<T>;
    constexpr int32_t mant_nbits = __fp_mant_nbits_v<__fp_format_of_v<T>>;
    constexpr int32_t exp_max = __fp_exp_max_v<__fp_format_of_v<T>>;
    constexpr int32_t exp_bias = __fp_exp_bias_v<__fp_format_of_v<T>>;
    constexpr T ln2 = static_cast<T>(0.693147180559945309417232121458176568L);
    constexpr int32_t max_allowed_exponent = (exp_max / 4) - 2;
    constexpr uint_t max_allowed_val_as_uint =
        (uint_t(max_allowed_exponent + exp_bias) << mant_nbits) | __fp_explicit_bit_mask_of_v<T>;

    const uint_t max_bits = ::asc::std::__fp_get_storage(::asc::std::fmax(realx, imagx));
    if (max_bits <= max_allowed_val_as_uint) {
        return {realx, imagx, T(0)};
    }
    const int32_t exp_biased = static_cast<int32_t>(max_bits >> mant_nbits);
    const uint_t exp_reduce_factor =
        (uint_t((2 * exp_max) + max_allowed_exponent - exp_biased) << mant_nbits) | __fp_explicit_bit_mask_of_v<T>;
    const T factor = ::asc::std::__fp_from_storage<T>(exp_reduce_factor);
    const T log_scale = static_cast<T>((exp_biased - exp_max) - max_allowed_exponent) * ln2;
    return {realx * factor, imagx * factor, log_scale};
}

template <class T>
using __hilo = __asc_asinh_sqrt_return_hilo<T>;

// The branch points lie on the imaginary axis for asinh and the real
// axis for acosh. In either orientation the radicand is
// (|z|^2 + 1)^2 - 4 * axis^2. The high part of norm_sq is axis^2,
// with the off-axis square accumulated entirely in the low part.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline __hilo<T> __radicand(
    __hilo<T> norm_sq, T axis_sq_lo) noexcept
{
    const T plus_one_hi = norm_sq.hi + T(1);
    const T plus_one_lo = norm_sq.lo - ((plus_one_hi - T(1)) - norm_sq.hi);
    const T square_hi = plus_one_hi * plus_one_hi;
    T square_lo = ::asc::std::fma(plus_one_hi, plus_one_hi, -square_hi);
    square_lo = ::asc::std::fma(plus_one_lo, T(2) * plus_one_hi + plus_one_lo, square_lo);

    const T hi = square_hi - T(4) * norm_sq.hi;
    T lo = (square_hi - hi) - T(4) * norm_sq.hi;
    lo += square_lo - T(4) * axis_sq_lo;
    return {hi, lo};
}

// Near a branch point, factor the radicand to avoid cancellation.
// Retain the off-axis square in the small factor.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline __hilo<T>
__branch_radicand(T axis, T off_axis) noexcept
{
    const T term1_hi = (T(1) - axis) * (T(1) - axis);
    const T term1_lo = ::asc::std::fma(T(1) - axis, T(1) - axis, -term1_hi) + off_axis * off_axis;

    const T term2_sum_hi = T(1) + axis;
    const T term2_sum_lo = (T(1) - term2_sum_hi) + axis;
    const T term2_sq_hi = term2_sum_hi * term2_sum_hi;
    T term2_sq_lo = ::asc::std::fma(term2_sum_hi, term2_sum_hi, -term2_sq_hi);
    term2_sq_lo += T(2) * term2_sum_hi * term2_sum_lo;

    const T hi = term1_hi * term2_sq_hi;
    T lo = ::asc::std::fma(term1_hi, term2_sq_hi, -hi);
    lo += term1_hi * term2_sq_lo + term1_lo * term2_sq_hi;
    return {hi, lo};
}

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline __hilo<T> __extended_sqrt(
    __hilo<T> radicand, T off_axis) noexcept
{
    const T hi = radicand.hi + radicand.lo;
    const T lo = -((hi - radicand.hi) - radicand.lo);
    const auto root = ::asc::std::__internal_double_T_sqrt_unsafe<T>(hi, lo);
    // The reciprocal square root can overflow after squaring near zero.
    if (hi <= T(2) * ::asc::std::__fp_min<T>()) {
        return {T(2) * off_axis, T(0)};
    }
    return root;
}

template <class T>
struct __root_terms {
    T real;
    T imag;
    T linear;
    __hilo<T> norm_sq;
    __hilo<T> magnitude;
};

// Compute the larger component of sqrt(z^2 +/- 1) directly. Recover the
// other by division and save the linear approximation for tiny off_axis.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline __root_terms<T>
__compute_root(T axis, T off_axis, T diff, bool near_branch) noexcept
{
    const T axis_sq_hi = axis * axis;
    const T axis_sq_lo = ::asc::std::fma(axis, axis, -axis_sq_hi);
    const __hilo<T> norm_sq{axis_sq_hi, ::asc::std::fma(off_axis, off_axis, axis_sq_lo)};
    const auto radicand = near_branch ? __branch_radicand(axis, off_axis) : __radicand(norm_sq, axis_sq_lo);
    const auto magnitude = __extended_sqrt(radicand, off_axis);

    const T inside = T(0.5) * (::asc::std::fabs(diff) + magnitude.hi);
    const T recip_sqrt = ::asc::std::__internal_rsqrt_inverse_hyperbloic<T>(inside);
#if asc_stl_lib_detail_simt_compilation()
    const T primary = recip_sqrt * inside;
#else
    const T primary = ::asc::std::sqrt(inside);
#endif
    const T linear = off_axis * recip_sqrt;
    const T secondary = axis * linear;
    const T real = diff > T(0) ? primary : secondary;
    const T imag = diff > T(0) ? secondary : primary;
    return {real, imag, linear, norm_sq, magnitude};
}

// Form |z + sqrt(z^2 +/- 1)|^2 - 1 with the compensation from both
// squared magnitudes. Group the smaller terms before adding the high part.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_inline T __log_magnitude(
    const __root_terms<T>& root, T dot) noexcept
{
    const T m1 = root.magnitude.hi - T(1);
    const T rem = -((m1 + T(1)) - root.magnitude.hi);
    const T sum1 = root.norm_sq.hi + m1;
    const T sum2 = T(2) * dot;
    const T sum3 = (root.magnitude.lo + rem) + root.norm_sq.lo;
    return T(0.5) * ::asc::std::log1p(sum1 + (sum2 + sum3));
}

}  // namespace __inverse_hyperbolic_detail

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_opt complex<T> asinh(
    const complex<T>& value) noexcept
{
    namespace detail = __inverse_hyperbolic_detail;
    constexpr T pi = static_cast<T>(3.141592653589793238462643383279502884L);
    const T realx = ::asc::std::fabs(value.real());
    const T imagx = ::asc::std::fabs(value.imag());
    if (::asc::std::isinf(realx) || ::asc::std::isinf(imagx)) {
        return detail::__asinh_infinite(value, pi);
    }
    if (::asc::std::isnan(realx) && imagx == T(0)) {
        return value;
    }
    if (realx == T(0) && imagx == T(1)) {
        return complex<T>(value.real(), ::asc::std::copysign(T(0.5) * pi, value.imag()));
    }

    const auto x = detail::__scale_input(realx, imagx);
    constexpr T small = is_same_v<T, float> ? T(1.0e-5f) : T(1.0e-13);
    constexpr T close = is_same_v<T, float> ? T(0.9f) : T(0.98);
    const bool near_branch = x.real < small && close < x.imag && x.imag <= T(1);
    const T diff = x.real * x.real - (x.imag - T(1)) * (x.imag + T(1));
    const auto root = detail::__compute_root(x.imag, x.real, diff, near_branch);
    T ans_real = detail::__log_magnitude(root, x.real * root.real + x.imag * root.imag);
    const T ans_imag = ::asc::std::atan2(x.imag + root.imag, x.real + root.real);

    constexpr T tiny = is_same_v<T, float> ? T(6.0e-08f) : T(2.220446e-16);
    if (x.real < tiny && x.imag < T(1)) {
        ans_real = root.linear;
    }
    ans_real += x.log_scale;
    return complex<T>(::asc::std::copysign(ans_real, value.real()), ::asc::std::copysign(ans_imag, value.imag()));
}

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_inverse_hyperbolic_opt complex<T> acosh(
    const complex<T>& value) noexcept
{
    namespace detail = __inverse_hyperbolic_detail;
    constexpr T pi = static_cast<T>(3.141592653589793238462643383279502884L);
    const T realx = ::asc::std::fabs(value.real());
    const T imagx = ::asc::std::fabs(value.imag());
    if (::asc::std::isinf(realx) || ::asc::std::isinf(imagx)) {
        return detail::__acosh_infinite(value, pi);
    }
    if (realx == T(0) && ::asc::std::isnan(imagx)) {
        return complex<T>(::asc::std::numeric_limits<T>::quiet_NaN(), T(0.5) * pi);
    }
    if (realx == T(1) && imagx == T(0)) {
        const T angle = value.real() == T(1) ? T(0) : pi;
        return complex<T>(T(0), ::asc::std::copysign(angle, value.imag()));
    }

    const auto x = detail::__scale_input(realx, imagx);
    constexpr T small = is_same_v<T, float> ? T(1.0e-6f) : T(1.0e-8);
    constexpr T close = is_same_v<T, float> ? T(0.99f) : T(0.99999);
    const bool near_branch = x.imag < small && close < x.real && x.real <= T(1);
    const T diff = (x.real - T(1)) * (x.real + T(1)) - x.imag * x.imag;
    const auto root = detail::__compute_root(x.real, x.imag, diff, near_branch);
    T ans_real = detail::__log_magnitude(root, x.imag * root.imag + x.real * root.real);
    // Restore both signs before atan2 to select the correct side of the cut.
    const T atan2_input1 = ::asc::std::copysign(x.imag + root.imag, value.imag());
    const T atan2_input2 = ::asc::std::copysign(x.real + root.real, value.real());
    const T ans_imag = ::asc::std::atan2(atan2_input1, atan2_input2);

    constexpr T tiny = is_same_v<T, float> ? T(1.0e-06f) : T(1.0e-14);
    if (x.imag < tiny && x.real < T(1)) {
        ans_real = root.linear;
    }
    ans_real += x.log_scale;
    return complex<T>(ans_real, ::asc::std::copysign(ans_imag, value.imag()));
}

#undef asc_stl_lib_detail_inverse_hyperbolic_inline
#undef asc_stl_lib_detail_inverse_hyperbolic_opt

namespace __inverse_hyperbolic_detail {

// Scale the argument of log1p to avoid overflow for large values and
// underflow in the denominator close to the poles.
template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API T __atanh_log_argument(
    T realx, T imagx, T small_bound, bool x_reduced_small) noexcept
{
    constexpr int32_t mant_nbits = __fp_mant_nbits_v<__fp_format_of_v<T>>;
    const bool x_big =
        (realx * realx + imagx * imagx == numeric_limits<T>::infinity());  // NOLINT(build/include_what_you_use)

    const T two_m_x_large_scale_factor = T{T(0.25) * small_bound};
    T scaled_realx = realx;
    T scaled_imagx = imagx;
    if (x_big) {
        scaled_realx *= two_m_x_large_scale_factor;
        scaled_imagx *= two_m_x_large_scale_factor;
    } else {
        scaled_realx -= T(1.0);
    }

    // Separately get the top and bottom of:
    //      4.0 * real / ((1.0 - real)^2 + imag^2)
    T numerator = realx;  // Move the 4.0 factor below.
    T denominator = T(0.25) * (scaled_realx * scaled_realx + scaled_imagx * scaled_imagx);

    if (x_reduced_small) {
        // We want log1p(2.0 / imagx), however imagx can be denormal. Multiply
        // by 2^25, and account for it after log1p.
        numerator = T(1);

        // 2^25 for float, 2^54 for double.
        constexpr int32_t denormal_scale_exp = mant_nbits + 2;
        const T denormal_scale = ::asc::std::__fp_set_exp<T>(T(1), denormal_scale_exp);

        denominator = (imagx * denormal_scale);
    }

    T pre_log1p = numerator * (T(1) / denominator);

    // Correct for overflow:
    if (x_big) {
        // two_m_x_large_scale_factor^2 is denormal and causes issues, so we
        // multiply separately twice:
        pre_log1p = (pre_log1p * two_m_x_large_scale_factor) * two_m_x_large_scale_factor;
    }
    return pre_log1p;
}

}  // namespace __inverse_hyperbolic_detail

// atanh

template <class T>
asc_stl_lib_nodiscard CANN_ASC_STL_HOST_SIMT_API complex<T> atanh(const complex<T>& value) noexcept
{
    constexpr int32_t mant_nbits = __fp_mant_nbits_v<__fp_format_of_v<T>>;
    constexpr int32_t exp_bias = __fp_exp_bias_v<__fp_format_of_v<T>>;

    constexpr T pi = static_cast<T>(3.141592653589793238462643383279502884L);
    constexpr T ln2 = static_cast<T>(0.693147180559945309417232121458176568L);

    const T realx = ::asc::std::fabs(value.real());
    const T imagx = ::asc::std::fabs(value.imag());

    if (!::asc::std::isfinite(value.real()) || !::asc::std::isfinite(value.imag())) {
        if (::asc::std::isnan(value.imag())) {
            if (::asc::std::isinf(value.real()) || value.real() == T(0)) {
                return complex<T>(::asc::std::copysign(T(0), value.real()), value.imag());
            }
            return complex<T>{value.imag(), value.imag()};
        }
        if (::asc::std::isinf(value.real()) || ::asc::std::isinf(value.imag())) {
            return complex<T>{
                ::asc::std::copysign(T(0), value.real()), ::asc::std::copysign(T(0.5) * pi, value.imag())};
        }
    }

    // A case that for various reasons does not pass easily through the
    // algorithm below:
    if ((realx == T(1)) && (imagx == T(0))) {
        return complex<T>{
            ::asc::std::copysign(numeric_limits<T>::infinity(), value.real()),  // NOLINT(build/include_what_you_use)
            value.imag()};
    }

    // The real part uses log1p(4 * realx / ((realx - 1)^2 + imagx^2)) / 4.
    constexpr int32_t small_bound_exp = -(exp_bias / 2);
    const T small_bound = ::asc::std::__fp_set_exp<T>(T(1), small_bound_exp);
    const bool x_reduced_small = (realx == T(1)) && (imagx <= small_bound);
    const T pre_log1p = __inverse_hyperbolic_detail::__atanh_log_argument(realx, imagx, small_bound, x_reduced_small);
    T ans_real = T(0.25) * ::asc::std::log1p(pre_log1p);

    const T atan2_input1 = value.imag();
    // 0.5 * (real^2 + imag^2 - 1)
    const T atan2_input2 =
        T(-0.5) * (::asc::std::fma(value.imag(), value.imag(), ::asc::std::fma(value.real(), value.real(), -T(1))));

    const T ans_imag = T(0.5) * ::asc::std::atan2(atan2_input1, atan2_input2);

    if (x_reduced_small) {
        // Getting (mant_bits + 3) * ln2 via templated arithmetic gives us one
        // less bit of accuracy than using a single constant alas.
        constexpr T ans_real_small_correction = T(0.5) * T{mant_nbits + 3} * ln2;
        ans_real = ::asc::std::fma(T(2), ans_real, ans_real_small_correction);
    }

    return complex<T>{::asc::std::copysign(ans_real, value.real()), ans_imag};
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_complex_inverse_hyperbolic_functions_h
