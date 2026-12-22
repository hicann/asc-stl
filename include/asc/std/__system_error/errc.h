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

#ifndef asc_stl_lib_guard_std_detail_system_error_errc_h
#define asc_stl_lib_guard_std_detail_system_error_errc_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// Single source of the lightweight errc subset (consumed by charconv and the
// system_error facade through lightweight_error.h). The enumerator values
// mirror the Linux errno numbers: EINVAL = 22, ERANGE = 34, EOVERFLOW = 75.
#ifndef CANN_ASC_STL_DETAIL_ERRC_DEFINED
#define CANN_ASC_STL_DETAIL_ERRC_DEFINED
enum class errc { invalid_argument = 22, result_out_of_range = 34, value_too_large = 75 };
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_system_error_errc_h
