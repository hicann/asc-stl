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

#ifndef asc_stl_lib_guard_std_detail_cmath_backend_h
#define asc_stl_lib_guard_std_detail_cmath_backend_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if asc_stl_lib_detail_simt_compilation()
#include <simt_api/math_functions.h>
#define asc_stl_lib_detail_float_math_call(function, builtin, arguments) ::function arguments
#else
#define asc_stl_lib_detail_float_math_call(function, builtin, arguments) builtin arguments
#endif

// Functions routed through FLOAT_MATH_CALL to libm/simt_api are not
// constant-evaluable on the device side, so the constexpr marker is
// host-only.
#if asc_stl_lib_detail_device_compilation()
#define asc_stl_lib_detail_cmath_runtime_constexpr
#else
#define asc_stl_lib_detail_cmath_runtime_constexpr constexpr
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

namespace __cmath_backend {
inline constexpr bool simt_available = asc_stl_lib_detail_simt_compilation() != 0;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cmath_backend_h
