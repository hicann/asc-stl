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

#ifndef asc_stl_lib_guard_std_detail_cmath_isfinite_h
#define asc_stl_lib_guard_std_detail_cmath_isfinite_h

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

//! @brief Finite check through the storage representation: inspect only the
//! exponent field — all-ones means NaN or infinity, everything else (zero,
//! subnormal and normal numbers alike) is finite. Bit-exact with the reference
//! semantics, constexpr and free of floating-point arithmetic on every
//! compilation path, host and AI-core alike.
template <class Tp>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool __isfinite_impl(Tp x) noexcept
{
    static_assert(is_floating_point_v<Tp>, "Only standard floating-point types are supported");
    return (::asc::std::__fp_get_storage(x) & __fp_exp_mask_of_v<Tp>) != __fp_exp_mask_of_v<Tp>;
}

//! @brief Reports whether @p x is a finite value (zero, subnormal or normal —
//! not NaN, not infinity).
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isfinite(float x) noexcept
{
    return ::asc::std::__isfinite_impl(x);
}

asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isfinite(double x) noexcept
{
    return ::asc::std::__isfinite_impl(x);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isfinite(long double x) noexcept
{
    return ::asc::std::__isfinite_impl(x);
}
#endif  // asc_stl_lib_detail_has_long_double()

//! @brief Extended floating point (half/bfloat16/fp8 family) isfinite:
//! FP8 encodings are classified directly in their original format; other
//! extended formats use the supported float conversion.
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isfinite(Tp x) noexcept
{
    if constexpr (__fp_format_of_v<Tp> == __fp_format::__fp8_e4m3 || __fp_format_of_v<Tp> == __fp_format::__fp8_e5m2 ||
        __fp_format_of_v<Tp> == __fp_format::__fp8_e8m0) {
        const int classification = ::asc::std::__fpclassify_impl(x);
        return classification != 0 && classification != 1;
    } else {
        return ::asc::std::isfinite(::asc::std::__fp_cast<float>(x));
    }
}

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isfinite(Tp) noexcept
{
    return true;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_isfinite_h
