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

#ifndef asc_stl_lib_experimental_detail_compiler_config_h
#define asc_stl_lib_experimental_detail_compiler_config_h

#include <asc/__config>

// Forward the standard layer's compiler settings to the experimental headers.
#if defined(asc_stl_lib_detail_implicit_system_header_gcc) && \
    !defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#define asc_stl_lib_experimental_detail_implicit_system_header_gcc 1
#endif
#if defined(asc_stl_lib_detail_implicit_system_header_clang) && \
    !defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#define asc_stl_lib_experimental_detail_implicit_system_header_clang 1
#endif
#if defined(asc_stl_lib_detail_implicit_system_header_msvc) && \
    !defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#define asc_stl_lib_experimental_detail_implicit_system_header_msvc 1
#endif

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#define asc_stl_lib_experimental_host asc_stl_lib_host
#define asc_stl_lib_experimental_host_device asc_stl_lib_host_device
#define asc_stl_lib_experimental_device_fn asc_stl_lib_device
#define asc_stl_lib_experimental_detail_builtin_trap() asc_stl_lib_detail_builtin_trap()

#endif  // asc_stl_lib_experimental_detail_compiler_config_h
