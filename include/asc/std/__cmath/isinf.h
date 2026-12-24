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

#ifndef asc_stl_lib_guard_std_detail_cmath_isinf_h
#define asc_stl_lib_guard_std_detail_cmath_isinf_h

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
#include <asc/std/__cmath/fpclassify.h>
#include <asc/std/__floating_point/cast.h>
#include <asc/std/__floating_point/mask.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_floating_point.h>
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

//! @brief Infinity check through the storage representation: the exponent
//! field is all ones and the significand keeps only the explicit integer bit
//! (zero for implicit-bit formats, the top significand bit for the x87
//! extended layout) — false for NaNs, bit-exact with the reference semantics,
//! constexpr and free of floating-point arithmetic on every compilation
//! path, host and AI-core alike.
template <class Tp>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool __isinf_impl(Tp x) noexcept
{
    static_assert(is_floating_point_v<Tp>, "Only standard floating-point types are supported");
    return (::asc::std::__fp_get_storage(x) & __fp_exp_mant_mask_of_v<Tp>) ==
        static_cast<__fp_storage_of_t<Tp>>(__fp_exp_mask_of_v<Tp> | __fp_explicit_bit_mask_of_v<Tp>);
}

//! @brief Reports whether @p x is an infinity.
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isinf(float x) noexcept
{
    return ::asc::std::__isinf_impl(x);
}

asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isinf(double x) noexcept
{
    return ::asc::std::__isinf_impl(x);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isinf(long double x) noexcept
{
    return ::asc::std::__isinf_impl(x);
}
#endif  // asc_stl_lib_detail_has_long_double()

//! @brief Extended floating point (half/bfloat16/fp8 family) isinf:
//! FP8 encodings are classified directly in their original format; other
//! extended formats use the supported float conversion.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isinf(Tp x) noexcept
{
    if constexpr (__fp_format_of_v<Tp> == __fp_format::__fp8_e4m3 || __fp_format_of_v<Tp> == __fp_format::__fp8_e5m2 ||
        __fp_format_of_v<Tp> == __fp_format::__fp8_e8m0) {
        const int classification = ::asc::std::__fpclassify_impl(x);
        return classification == 1;
    } else {
        return ::asc::std::isinf(::asc::std::__fp_cast<float>(x));
    }
}

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isinf(Tp) noexcept
{
    return false;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_isinf_h
