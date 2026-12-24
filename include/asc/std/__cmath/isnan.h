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

#ifndef asc_stl_lib_guard_std_detail_cmath_isnan_h
#define asc_stl_lib_guard_std_detail_cmath_isnan_h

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
#include <asc/std/__bit/bit_cast.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_extended_floating_point.h>
#include <asc/std/__type_traits/is_floating_point.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/cstdint>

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

// Inline definition of the asc_stl_lib_detail_has_float128() gate: __float128
// needs __int128, a Linux non-ARM64 target, a compiler that advertises the type,
// host compilation only, and GCC must not run strict-ANSI without extended
// numeric literals.
#if !defined(asc_stl_lib_detail_has_float128)
#define asc_stl_lib_detail_has_float128() 0
#if (defined(__SIZEOF_FLOAT128__) || defined(__FLOAT128__)) && defined(__SIZEOF_INT128__) &&          \
    (defined(__linux__) || defined(__LP64__)) &&                                                      \
    !(defined(__aarch64__) || defined(_M_ARM64) || defined(_M_ARM64EC)) &&                            \
    !defined(asc_stl_lib_disable_float128_support) && !defined(asc_stl_lib_disable_int128_support) && \
    !asc_stl_lib_detail_device_compilation() &&                                                       \
    !(defined(__GNUC__) && !defined(__clang__) && defined(__STRICT_ANSI__) &&                         \
        !defined(asc_stl_lib_gcc_has_extended_numeric_literals))
#undef asc_stl_lib_detail_has_float128
#define asc_stl_lib_detail_has_float128() 1
#endif
#endif  // asc_stl_lib_detail_has_float128

CANN_ASC_STL_BEGIN_NAMESPACE

template <class Tp>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool __isnan_impl(Tp x) noexcept
{
    static_assert(is_floating_point_v<Tp>, "Only standard floating-point types are supported");
#if asc_stl_lib_detail_device_compilation()
    if constexpr (sizeof(Tp) == sizeof(uint32_t)) {
        const auto bits = ::asc::std::bit_cast<uint32_t>(x);
        return (bits & uint32_t{0x7fffffffu}) > uint32_t{0x7f800000u};
    } else {
        const auto bits = ::asc::std::bit_cast<uint64_t>(x);
        return (bits & uint64_t{0x7fffffffffffffffull}) > uint64_t{0x7ff0000000000000ull};
    }
#else
    return x != x;
#endif
}

asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(float x) noexcept
{
#if asc_stl_lib_detail_device_compilation()
    return __builtin_isnan(x);
#else
    return ::asc::std::__isnan_impl(x);
#endif
}

asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(double x) noexcept
{
    return ::asc::std::__isnan_impl(x);
}

#if asc_stl_lib_detail_has_long_double()
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(long double x) noexcept
{
    return ::asc::std::__isnan_impl(x);
}
#endif  // asc_stl_lib_detail_has_long_double()

#if asc_stl_lib_detail_has_float128()
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(__float128 x) noexcept
{
    return x != x;
}
#endif  // asc_stl_lib_detail_has_float128()

template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(Tp x) noexcept
{
    if constexpr (__fp_format_of_v<Tp> == __fp_format::__fp8_e4m3 || __fp_format_of_v<Tp> == __fp_format::__fp8_e5m2 ||
        __fp_format_of_v<Tp> == __fp_format::__fp8_e8m0) {
        const int classification = ::asc::std::__fpclassify_impl(x);
        return classification == 0;
    } else {
        return ::asc::std::isnan(::asc::std::__fp_cast<float>(x));
    }
}

template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool isnan(Tp) noexcept
{
    return false;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_isnan_h
