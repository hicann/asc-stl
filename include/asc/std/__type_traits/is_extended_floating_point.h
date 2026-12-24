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
#ifndef asc_stl_lib_guard_std_detail_type_traits_is_extended_floating_point_h
#define asc_stl_lib_guard_std_detail_type_traits_is_extended_floating_point_h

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
#include <asc/std/__type_traits/remove_cv.h>

// <asc/__config> does not define the extended-data-type capability gates.
// half and bfloat16_t are baseline CCE scalar types, so they are available in
// every ASC device compilation mode.
#if !defined(asc_stl_lib_detail_has_half)
#if asc_stl_lib_detail_device_compilation()
#define asc_stl_lib_detail_has_half() 1
#else
#define asc_stl_lib_detail_has_half() 0
#endif
#endif  // asc_stl_lib_detail_has_half

#if !defined(asc_stl_lib_detail_has_bfloat16)
#if asc_stl_lib_detail_device_compilation()
#define asc_stl_lib_detail_has_bfloat16() 1
#else
#define asc_stl_lib_detail_has_bfloat16() 0
#endif
#endif  // asc_stl_lib_detail_has_bfloat16

// AI-core family detection: the stable family markers are the dedicated
// toolchain macros __DAV_C310__ / __DAV_C310_VEC__; legacy __NPU_ARCH__ values
// are toolchain-version dependent and kept only as a secondary fallback.
#if !defined(asc_stl_lib_detail_aicore_arch_is_950)
#if asc_stl_lib_detail_device_compilation() &&             \
    (defined(__DAV_C310__) || defined(__DAV_C310_VEC__) || \
        (defined(__NPU_ARCH__) && (__NPU_ARCH__ == 5102 || __NPU_ARCH__ == 5161 || __NPU_ARCH__ == 3101)))
#define asc_stl_lib_detail_aicore_arch_is_950() 1
#else
#define asc_stl_lib_detail_aicore_arch_is_950() 0
#endif
#endif  // asc_stl_lib_detail_aicore_arch_is_950

#if !defined(asc_stl_lib_detail_aicore_arch_is_c310)
#if asc_stl_lib_detail_device_compilation() && !asc_stl_lib_detail_aicore_arch_is_950() && \
    (defined(__DAV_C310__) || defined(__DAV_C310_VEC__))
#define asc_stl_lib_detail_aicore_arch_is_c310() 1
#else
#define asc_stl_lib_detail_aicore_arch_is_c310() 0
#endif
#endif  // asc_stl_lib_detail_aicore_arch_is_c310

// The FP8 scalar spellings (e4m3, e5m2, e8m0) are builtin types on the 950
// family in both compilation modes; the C310 family provides them in
// mixed-mode builds only.
#if !defined(asc_stl_lib_detail_has_fp8_e4m3)
#if asc_stl_lib_detail_aicore_arch_is_950() || \
    (asc_stl_lib_detail_aicore_arch_is_c310() && !asc_stl_lib_detail_simt_compilation())
#define asc_stl_lib_detail_has_fp8_e4m3() 1
#else
#define asc_stl_lib_detail_has_fp8_e4m3() 0
#endif
#endif  // asc_stl_lib_detail_has_fp8_e4m3

#if !defined(asc_stl_lib_detail_has_fp8_e5m2)
#if asc_stl_lib_detail_aicore_arch_is_950() || \
    (asc_stl_lib_detail_aicore_arch_is_c310() && !asc_stl_lib_detail_simt_compilation())
#define asc_stl_lib_detail_has_fp8_e5m2() 1
#else
#define asc_stl_lib_detail_has_fp8_e5m2() 0
#endif
#endif  // asc_stl_lib_detail_has_fp8_e5m2

#if !defined(asc_stl_lib_detail_has_fp8_e8m0)
#if asc_stl_lib_detail_aicore_arch_is_950() || \
    (asc_stl_lib_detail_aicore_arch_is_c310() && !asc_stl_lib_detail_simt_compilation())
#define asc_stl_lib_detail_has_fp8_e8m0() 1
#else
#define asc_stl_lib_detail_has_fp8_e8m0() 0
#endif
#endif  // asc_stl_lib_detail_has_fp8_e8m0

// <asc/__config> does not define the asc_stl_lib_detail_has_float128() gate
// (same inline copy as __floating_point/native_type.h): __float128 needs
// __int128, a Linux non-ARM64 target, a compiler that advertises the type,
// host compilation only (CCE device compilation does not support __float128),
// and GCC must not run strict-ANSI without extended numeric literals (no q/Q
// floating point literals under __STRICT_ANSI__).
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

template <class T>
inline constexpr bool __is_extended_floating_point_v = false;

#if asc_stl_lib_detail_has_half()
template <>
inline constexpr bool __is_extended_floating_point_v<half> = true;
#endif  // asc_stl_lib_detail_has_half()

#if asc_stl_lib_detail_has_bfloat16()
template <>
inline constexpr bool __is_extended_floating_point_v<bfloat16_t> = true;
#endif  // asc_stl_lib_detail_has_bfloat16()

#if asc_stl_lib_detail_has_fp8_e4m3()
template <>
inline constexpr bool __is_extended_floating_point_v<float8_e4m3_t> = true;
#endif  // asc_stl_lib_detail_has_fp8_e4m3()

#if asc_stl_lib_detail_has_fp8_e5m2()
template <>
inline constexpr bool __is_extended_floating_point_v<float8_e5m2_t> = true;
#endif  // asc_stl_lib_detail_has_fp8_e5m2()

#if asc_stl_lib_detail_has_fp8_e8m0()
template <>
inline constexpr bool __is_extended_floating_point_v<float8_e8m0_t> = true;
#endif  // asc_stl_lib_detail_has_fp8_e8m0()

// FP6 E2M3, FP6 E3M2, and FP4 E2M1 have no scalar equivalent in ASC SIMT,
// so no specializations are provided for those formats.

#if asc_stl_lib_detail_has_float128()
template <>
inline constexpr bool __is_extended_floating_point_v<__float128> = true;
#endif  // asc_stl_lib_detail_has_float128()

template <class T>
inline constexpr bool __is_cv_extended_floating_point_v = __is_extended_floating_point_v<asc::std::remove_cv_t<T>>;

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_extended_floating_point_h
