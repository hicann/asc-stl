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

#ifndef asc_stl_lib_guard_detail_attributes_h
#define asc_stl_lib_guard_detail_attributes_h

#if defined(__has_attribute)
#define asc_stl_lib_detail_has_attribute(attribute) __has_attribute(attribute)
#else
#define asc_stl_lib_detail_has_attribute(attribute) 0
#endif

#if defined(__has_cpp_attribute)
#define asc_stl_lib_detail_has_cpp_attribute(attribute) __has_cpp_attribute(attribute)
#else
#define asc_stl_lib_detail_has_cpp_attribute(attribute) 0
#endif

#if asc_stl_lib_detail_has_cpp_attribute(nodiscard)
#define asc_stl_lib_nodiscard [[nodiscard]]
#else
#define asc_stl_lib_nodiscard
#endif

#if ((defined(_MSVC_LANG) && _MSVC_LANG >= 202002L) || (!defined(_MSVC_LANG) && __cplusplus >= 202002L)) && \
    asc_stl_lib_detail_has_cpp_attribute(no_unique_address)
#define asc_stl_lib_no_unique_address [[no_unique_address]]
#else
#define asc_stl_lib_no_unique_address
#endif

// CCE and the pure-SIMT wrapper frontend reject (or mis-codegen) the
// [[noreturn]] attribute on AI Core device functions (observed with the
// 2026-09 BiSheng/CCE toolchains), so the attribute is deliberately dropped
// there and the macro expands to nothing. Do not "fix" the empty branch by
// reinstating the attribute on device compilers; only host compilers keep
// the annotation.
#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_noreturn
#else
#define asc_stl_lib_noreturn [[noreturn]]
#endif

#if asc_stl_lib_detail_has_attribute(always_inline)
#define asc_stl_lib_detail_force_inline __attribute__((always_inline))
#else
#define asc_stl_lib_detail_force_inline
#endif

#if asc_stl_lib_detail_has_attribute(noinline)
#define asc_stl_lib_detail_no_inline __attribute__((noinline))
#else
#define asc_stl_lib_detail_no_inline
#endif

#endif  // asc_stl_lib_guard_detail_attributes_h
