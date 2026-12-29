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

#ifndef asc_stl_lib_guard_std_detail_exception_out_of_range_h
#define asc_stl_lib_guard_std_detail_exception_out_of_range_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__utility/exception_guard.h>

// Mixed translation units must not expose the throwing Host overloads.
#if asc_stl_lib_detail_hosted() && !asc_stl_lib_detail_device_compilation() && asc_stl_lib_detail_has_exceptions() && \
    __has_include(<stdexcept>)
#include <stdexcept>

#define asc_stl_lib_detail_has_host_out_of_range() 1

asc_stl_lib_begin_namespace

asc_stl_lib_noreturn asc_stl_lib_host_api void __throw_out_of_range(const char* message)
{
    throw ::std::out_of_range(message);
}

asc_stl_lib_end_namespace

#else
#define asc_stl_lib_detail_has_host_out_of_range() 0
#endif

#endif  // asc_stl_lib_guard_std_detail_exception_out_of_range_h
