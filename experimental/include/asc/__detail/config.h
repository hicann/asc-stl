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

#ifndef asc_stl_lib_experimental_detail_config_h
#define asc_stl_lib_experimental_detail_config_h

#include "compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_experimental_device 1
#define asc_stl_lib_experimental_pure_simt 1
#define asc_stl_lib_experimental_simd 0
#define asc_stl_lib_experimental_simt_fn __aicore__
#elif defined(__CCE__)
#define asc_stl_lib_experimental_device 1
#define asc_stl_lib_experimental_pure_simt 0
#define asc_stl_lib_experimental_simd 1
#define asc_stl_lib_experimental_simt_fn __simt_callee__
#else
#define asc_stl_lib_experimental_device 0
#define asc_stl_lib_experimental_pure_simt 0
#define asc_stl_lib_experimental_simd 0
#endif

#if asc_stl_lib_experimental_simd && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
#define asc_stl_lib_experimental_registers 1
#else
#define asc_stl_lib_experimental_registers 0
#endif

#if !asc_stl_lib_experimental_device && defined(asc_stl_lib_experimental_enable_acl) && \
    asc_stl_lib_experimental_enable_acl
#define asc_stl_lib_experimental_acl 1
#else
#define asc_stl_lib_experimental_acl 0
#endif

#endif  // asc_stl_lib_experimental_detail_config_h
