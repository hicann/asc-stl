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

#ifndef asc_stl_lib_experimental_mdspan_dlpack_abi_h
#define asc_stl_lib_experimental_mdspan_dlpack_abi_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/config.h"

#if !asc_stl_lib_experimental_device && (defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)) && \
    __has_include(<dlpack/dlpack.h>)
#include <dlpack/dlpack.h>
#if DLPACK_MAJOR_VERSION == 1 && DLPACK_MINOR_VERSION >= 3
#define asc_stl_lib_experimental_mdspan_dlpack 1
#endif
#endif

#ifndef asc_stl_lib_experimental_mdspan_dlpack
#define asc_stl_lib_experimental_mdspan_dlpack 0
#endif

#endif  // asc_stl_lib_experimental_mdspan_dlpack_abi_h
