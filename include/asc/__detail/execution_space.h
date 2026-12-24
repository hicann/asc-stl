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

#ifndef asc_stl_lib_guard_detail_execution_space_h
#define asc_stl_lib_guard_detail_execution_space_h

// Design decision (do not "fix"): under CCE the whole translation unit is
// treated as a device compilation (DEVICE_COMPILATION() == 1) even for its
// host-qualified functions, so host fast paths gated on
// `!DEVICE_COMPILATION()` never activate inside a CCE unit - the frozen
// hosted/device double gate degrades to its safe single gate there. This is
// deliberate: a mixed-SIMD unit may lower any function to AI Core code, and
// letting host-only symbols (host libc, acl runtime calls) leak into it is
// the failure mode this conservative reading prevents. Host fast paths
// activate only in pure host compilers (GCC/Clang/MSVC).

#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_detail_device_compilation() 1
#define asc_stl_lib_detail_simt_compilation() 1
#define asc_stl_lib_detail_simd_compilation() 0
#define asc_stl_lib_host
#define asc_stl_lib_device __aicore__
#define asc_stl_lib_host_device __aicore__
#define asc_stl_lib_simt_device __aicore__
#define asc_stl_lib_host_simt_device __aicore__
#elif defined(__CCE__)
#define asc_stl_lib_detail_device_compilation() 1
#define asc_stl_lib_detail_simt_compilation() 0
#define asc_stl_lib_detail_simd_compilation() 1
#define asc_stl_lib_host __host__
#define asc_stl_lib_device __aicore__
#define asc_stl_lib_host_device __host__ __aicore__
#define asc_stl_lib_simt_device
#define asc_stl_lib_host_simt_device __host__
#else
#define asc_stl_lib_detail_device_compilation() 0
#define asc_stl_lib_detail_simt_compilation() 0
#define asc_stl_lib_detail_simd_compilation() 0
#define asc_stl_lib_host
#define asc_stl_lib_device
#define asc_stl_lib_host_device
#define asc_stl_lib_simt_device
#define asc_stl_lib_host_simt_device
#endif

// Qualify a view's element type. Declare SIMT shared storage with __ubuf__ itself.
#if asc_stl_lib_detail_simd_compilation()
#define asc_stl_lib_simt_ubuf __ubuf__
#else
#define asc_stl_lib_simt_ubuf
#endif

#endif  // asc_stl_lib_guard_detail_execution_space_h
