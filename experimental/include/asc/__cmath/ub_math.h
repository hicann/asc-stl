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

#ifndef asc_stl_lib_experimental_cmath_ub_math_h
#define asc_stl_lib_experimental_cmath_ub_math_h

#include <asc/__detail/compiler_config.h>

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/config.h"
#include <asc/__detail/precondition.h>
#include <asc/std/span>
#include <asc/std/cstdint>
#if asc_stl_lib_experimental_registers
#include <simt_api/asc_simt.h>
#include <c_api/asc_simd.h>

namespace asc {
namespace detail {

template <class Operation, class D, class... Pointers>
__simt_vf__ __launch_bounds__(128) inline void math_tile(__ubuf__ D* dst, asc::std::size_t count, Pointers... inputs)
{
    for (asc::std::size_t i = threadIdx.x; i < count; i += blockDim.x) {
        dst[i] = static_cast<D>(Operation::apply(static_cast<float>(inputs[i])...));
    }
}

template <class Operation, class D, class... T>
__aicore__ inline void apply_math(
    asc::std::span<__ubuf__ D> dst, asc::std::span<__ubuf__ const T>... inputs) noexcept
{
    static_assert(((asc::std::is_same_v<T, float> || asc::std::is_same_v<T, half>) && ...),
        "UB math accepts float or native half");
#if defined(__DAV_C310_CUBE__)
    CANN_ASC_STL_DETAIL_PRECONDITION(false, "UB math requires an AIV core");
#else
    CANN_ASC_STL_DETAIL_PRECONDITION(((dst.size() == inputs.size()) && ...), "UB math lengths must match");
    if (dst.empty())
        return;
    CANN_ASC_STL_DETAIL_PRECONDITION(
        reinterpret_cast<asc::std::uintptr_t>(dst.data()) % 32 == 0 &&
            ((reinterpret_cast<asc::std::uintptr_t>(inputs.data()) % 32 == 0) && ...),
        "UB math requires 32-byte alignment");
    asc_vf_call<math_tile<Operation, D, decltype(inputs.data())...>>(
        dim3(128), dst.data(), dst.size(), inputs.data()...);
#endif
}

struct abs_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::fabsf(x);
    }
};

struct acos_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::acosf(x);
    }
};

struct acosh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::acoshf(x);
    }
};

struct asin_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::asinf(x);
    }
};

struct asinh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::asinhf(x);
    }
};

struct atan_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::atanf(x);
    }
};

struct atanh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::atanhf(x);
    }
};

struct ceil_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::ceilf(x);
    }
};

struct cos_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::cosf(x);
    }
};

struct cosh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::coshf(x);
    }
};

struct cyl_bessel_i0_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::cyl_bessel_i0f(x);
    }
};

struct erf_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::erff(x);
    }
};

struct erfc_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::erfcf(x);
    }
};

struct exp_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::expf(x);
    }
};

struct floor_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::floorf(x);
    }
};

struct fractional_part_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return x - ::truncf(x);
    }
};

struct lgamma_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::lgammaf(x);
    }
};

struct log_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::logf(x);
    }
};

struct log10_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::log10f(x);
    }
};

struct log2_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::log2f(x);
    }
};

struct rint_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::rintf(x);
    }
};

struct round_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::roundf(x);
    }
};

struct sin_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::sinf(x);
    }
};

struct sinh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::sinhf(x);
    }
};

struct sqrt_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::sqrtf(x);
    }
};

struct tan_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::tanf(x);
    }
};

struct tanh_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::tanhf(x);
    }
};

struct trunc_math_op {
    __simt_callee__ static float apply(float x) noexcept
    {
        return ::truncf(x);
    }
};

struct fma_math_op {
    __simt_callee__ static float apply(float x, float y, float z) noexcept
    {
        return ::fmaf(x, y, z);
    }
};

struct fmod_math_op {
    __simt_callee__ static float apply(float x, float y) noexcept
    {
        return ::fmodf(x, y);
    }
};

struct hypot_math_op {
    __simt_callee__ static float apply(float x, float y) noexcept
    {
        return ::hypotf(x, y);
    }
};

struct pow_math_op {
    __simt_callee__ static float apply(float x, float y) noexcept
    {
        return ::powf(x, y);
    }
};

struct isfinite_math_op {
    __simt_callee__ static bool apply(float x) noexcept
    {
        return ::isfinite(x);
    }
};

struct isinf_math_op {
    __simt_callee__ static bool apply(float x) noexcept
    {
        return ::isinf(x);
    }
};

struct isnan_math_op {
    __simt_callee__ static bool apply(float x) noexcept
    {
        return ::isnan(x);
    }
};

}  // namespace detail

template <class T>
__aicore__ inline void abs(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::abs_math_op>(dst, x);
}

template <class T>
__aicore__ inline void acos(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::acos_math_op>(dst, x);
}

template <class T>
__aicore__ inline void acosh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::acosh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void asin(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::asin_math_op>(dst, x);
}

template <class T>
__aicore__ inline void asinh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::asinh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void atan(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::atan_math_op>(dst, x);
}

template <class T>
__aicore__ inline void atanh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::atanh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void ceil(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::ceil_math_op>(dst, x);
}

template <class T>
__aicore__ inline void cos(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::cos_math_op>(dst, x);
}

template <class T>
__aicore__ inline void cosh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::cosh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void cyl_bessel_i0(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::cyl_bessel_i0_math_op>(dst, x);
}

template <class T>
__aicore__ inline void erf(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::erf_math_op>(dst, x);
}

template <class T>
__aicore__ inline void erfc(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::erfc_math_op>(dst, x);
}

template <class T>
__aicore__ inline void exp(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::exp_math_op>(dst, x);
}

template <class T>
__aicore__ inline void floor(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::floor_math_op>(dst, x);
}

template <class T>
__aicore__ inline void fractional_part(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::fractional_part_math_op>(dst, x);
}

template <class T>
__aicore__ inline void lgamma(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::lgamma_math_op>(dst, x);
}

template <class T>
__aicore__ inline void log(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::log_math_op>(dst, x);
}

template <class T>
__aicore__ inline void log10(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::log10_math_op>(dst, x);
}

template <class T>
__aicore__ inline void log2(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::log2_math_op>(dst, x);
}

template <class T>
__aicore__ inline void rint(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::rint_math_op>(dst, x);
}

template <class T>
__aicore__ inline void round(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::round_math_op>(dst, x);
}

template <class T>
__aicore__ inline void sin(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::sin_math_op>(dst, x);
}

template <class T>
__aicore__ inline void sinh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::sinh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void sqrt(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::sqrt_math_op>(dst, x);
}

template <class T>
__aicore__ inline void tan(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::tan_math_op>(dst, x);
}

template <class T>
__aicore__ inline void tanh(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::tanh_math_op>(dst, x);
}

template <class T>
__aicore__ inline void trunc(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::trunc_math_op>(dst, x);
}

template <class T>
__aicore__ inline void fma(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ const T> z,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::fma_math_op>(dst, x, y, z);
}

template <class T>
__aicore__ inline void fmod(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::fmod_math_op>(dst, x, y);
}

template <class T>
__aicore__ inline void hypot(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y,
    asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::hypot_math_op>(dst, x, y);
}

template <class T>
__aicore__ inline void pow(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::pow_math_op>(dst, x, y);
}

template <class T>
__aicore__ inline void isfinite(asc::std::span<__ubuf__ asc::std::uint8_t> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::isfinite_math_op>(dst, x);
}

template <class T>
__aicore__ inline void isinf(asc::std::span<__ubuf__ asc::std::uint8_t> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::isinf_math_op>(dst, x);
}

template <class T>
__aicore__ inline void isnan(asc::std::span<__ubuf__ asc::std::uint8_t> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte>) noexcept
{
    detail::apply_math<detail::isnan_math_op>(dst, x);
}

namespace detail {
// Compare the distance between the starts instead of constructing end
// pointers. The views have equal lengths and may refer to unrelated arrays.
template <class T>
__aicore__ inline bool sincos_disjoint(
    __ubuf__ const T* a, __ubuf__ const T* b, asc::std::size_t count) noexcept
{
    const auto x = reinterpret_cast<asc::std::uintptr_t>(a);
    const auto y = reinterpret_cast<asc::std::uintptr_t>(b);
    return (x < y ? y - x : x - y) / sizeof(T) >= count;
}
}  // namespace detail

template <class T>
__aicore__ inline void sincos(asc::std::span<__ubuf__ T> sine,
    asc::std::span<__ubuf__ T> cosine, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept
{
    // Validate the second output before the first store.
    CANN_ASC_STL_DETAIL_PRECONDITION(cosine.size() == src.size() &&
            (src.empty() || reinterpret_cast<asc::std::uintptr_t>(cosine.data()) % 32 == 0),
        "sincos requires an equally sized and aligned cosine output");
    CANN_ASC_STL_DETAIL_PRECONDITION(
        detail::sincos_disjoint<T>(sine.data(), cosine.data(), src.size()) &&
            detail::sincos_disjoint<T>(sine.data(), src.data(), src.size()) &&
            detail::sincos_disjoint<T>(cosine.data(), src.data(), src.size()),
        "sincos requires three non-overlapping ranges");
    asc::sin(sine, src, work);
    asc::cos(cosine, src, work);
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_cmath_ub_math_h
