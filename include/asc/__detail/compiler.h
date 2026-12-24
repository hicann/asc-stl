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

#ifndef asc_stl_lib_guard_detail_compiler_h
#define asc_stl_lib_guard_detail_compiler_h

// Fail early if an old build flag would silently change the selected implementation.
#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#error "Use asc_stl_lib_detail_implicit_system_header_gcc instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#error "Use asc_stl_lib_detail_implicit_system_header_clang instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#error "Use asc_stl_lib_detail_implicit_system_header_msvc instead"
#endif
#if defined(ASC_DISABLE_EXCEPTIONS)
#error "Use asc_stl_lib_disable_exceptions instead"
#endif
#if defined(ASC_DISABLE_FLOAT128_SUPPORT)
#error "Use asc_stl_lib_disable_float128_support instead"
#endif
#if defined(ASC_DISABLE_INT128_SUPPORT)
#error "Use asc_stl_lib_disable_int128_support instead"
#endif
#if defined(ASC_DISABLE_LONG_DOUBLE_SUPPORT)
#error "Use asc_stl_lib_disable_long_double_support instead"
#endif
#if defined(ASC_ENABLE_ASSERTIONS)
#error "Use asc_stl_lib_enable_assertions instead"
#endif
#if defined(ASC_ENABLE_DEVICE_ASSERTIONS)
#error "Use asc_stl_lib_enable_device_assertions instead"
#endif
#if defined(ASC_ENABLE_HOST_ASSERTIONS)
#error "Use asc_stl_lib_enable_host_assertions instead"
#endif
#if defined(ASC_GCC_HAS_EXTENDED_NUMERIC_LITERALS)
#error "Use asc_stl_lib_gcc_has_extended_numeric_literals instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_ENABLE_DEBUG_MODE)
#error "Use asc_stl_lib_detail_enable_debug_mode instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_ENABLE_FREESTANDING)
#error "Use asc_stl_lib_detail_enable_freestanding instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_NO_SIMT_LANEID)
#error "Use asc_stl_lib_detail_no_simt_laneid instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_LVALUE_REFERENCE_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_lvalue_reference_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_POINTER_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_pointer_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_REFERENCEABLE_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_referenceable_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_REFERENCE_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_reference_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_RVALUE_REFERENCE_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_rvalue_reference_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_IS_SCALAR_FALLBACK)
#error "Use asc_stl_lib_detail_use_is_scalar_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_REMOVE_CONST_FALLBACK)
#error "Use asc_stl_lib_detail_use_remove_const_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_REMOVE_CV_FALLBACK)
#error "Use asc_stl_lib_detail_use_remove_cv_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_REMOVE_POINTER_FALLBACK)
#error "Use asc_stl_lib_detail_use_remove_pointer_fallback instead"
#endif
#if defined(CANN_ASC_STL_DETAIL_USE_REMOVE_VOLATILE_FALLBACK)
#error "Use asc_stl_lib_detail_use_remove_volatile_fallback instead"
#endif
#if defined(CANN_ASC_STL_DISABLE_BISHENG_WORKAROUND)
#error "Use asc_stl_lib_disable_bisheng_workaround instead"
#endif
#if defined(CANN_ASC_STL_USE_SIMT_LAUNCH)
#error "Use asc_stl_lib_use_simt_launch instead"
#endif

// Compiler identity is additive, not exclusive: more than one of the flags
// below can be 1 at the same time. The legal combinations and the checking
// order downstream code should assume:
//
//   pure SIMT wrapper  -> PURE_SIMT=1, CLANG=1, GNUC=1 (clang frontend)
//   CCE (mixed SIMD)   -> CCE=1, CLANG=1, GNUC=1 (BiSheng is clang-based)
//   plain Clang        -> CLANG=1, GNUC=1
//   GCC                -> GCC=1 only (GCC is defined to exclude clang)
//   MSVC               -> MSVC=1 only
//
// GCC=1 therefore does NOT mean "not clang"; guard clang-specific behavior
// on COMPILER_CLANG and check it before checking GNUC wherever clang and
// real GCC differ (see diagnostics.h for an order-sensitive consumer). CCE
// and PURE_SIMT are checked first when they imply the device compilation
// environment.

#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_detail_compiler_pure_simt 1
#else
#define asc_stl_lib_detail_compiler_pure_simt 0
#endif

#if defined(__CCE__)
#define asc_stl_lib_detail_compiler_cce 1
#else
#define asc_stl_lib_detail_compiler_cce 0
#endif

#if defined(__clang__)
#define asc_stl_lib_detail_compiler_clang 1
#else
#define asc_stl_lib_detail_compiler_clang 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
#define asc_stl_lib_detail_compiler_gcc 1
#else
#define asc_stl_lib_detail_compiler_gcc 0
#endif

#if defined(_MSC_VER)
#define asc_stl_lib_detail_compiler_msvc 1
#else
#define asc_stl_lib_detail_compiler_msvc 0
#endif

// ---------------------------------------------------------------------------
// Freestanding environment detection
// ---------------------------------------------------------------------------
// CCE (AI Core kernel compilation) is treated as freestanding since it has
// no access to the host standard library. asc_stl_lib_detail_enable_freestanding
// lets a hosted build opt into the same stripped-down vocabulary; freestanding
// builds additionally lose typeid support.

// 纯 SIMT 设备编译（--enable-simt）下本工具链不定义 __CCE__，仅定义
// __NPU_COMPILER_INTERNAL_PURE_SIMT__（与 execution_space.h 的设备检测一致），
// 补入同一标记，保证设备侧（含 SIMT）一律判为 freestanding。
#if defined(asc_stl_lib_detail_enable_freestanding) || asc_stl_lib_detail_compiler_cce || \
    defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_detail_freestanding() 1
#define asc_stl_lib_detail_hosted() 0
#define asc_stl_lib_detail_no_typeid
#else
#define asc_stl_lib_detail_freestanding() 0
#define asc_stl_lib_detail_hosted() 1
#endif

// ---------------------------------------------------------------------------
// Device heap allocation capability
// ---------------------------------------------------------------------------
// CCE mixed-SIMD (aicore-lang) rejects general operator new/delete in AI Core
// code (experimentally confirmed, 2026-09-09). The CANN pure-SIMT wrapper
// mode lowers device new to dpp_alloc/dpp_dealloc calls; CANN 9.2 declares
// the symbols in __clang_dpp_runtime_wrapper.h but does not yet ship a
// library implementation. The compilation path and self-provided pool
// allocator both work on real 950 hardware (heap new/delete for arrays and
// class objects verified 2026-09-09). Gate allocation-dependent paths on this
// capability rather than on HOSTED alone.
#if asc_stl_lib_detail_compiler_cce && __has_include("simt_api/cooperative_groups.h") && !defined(__APPLE__)
#define asc_stl_lib_detail_has_device_heap() 1
#else
#define asc_stl_lib_detail_has_device_heap() 0
#endif

#endif  // asc_stl_lib_guard_detail_compiler_h
