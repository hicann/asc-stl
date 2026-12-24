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

#ifndef asc_stl_lib_guard_detail_precondition_h
#define asc_stl_lib_guard_detail_precondition_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/execution_space.h>

#if !defined(asc_stl_lib_detail_enable_debug_mode) && (defined(_DEBUG) || defined(DEBUG))
#define asc_stl_lib_detail_enable_debug_mode
#endif

// Select the current compilation pass. Do not define user switches or depend on
// the assert macro: <asc/std/cassert> may be included again with a new NDEBUG.
#if defined(asc_stl_lib_enable_assertions) || defined(asc_stl_lib_detail_enable_debug_mode) ||    \
    (asc_stl_lib_detail_device_compilation() && defined(asc_stl_lib_enable_device_assertions)) || \
    (!asc_stl_lib_detail_device_compilation() && defined(asc_stl_lib_enable_host_assertions))
#define asc_stl_lib_detail_assertions_enabled 1
#else
#define asc_stl_lib_detail_assertions_enabled 0
#endif

#if !asc_stl_lib_detail_assertions_enabled
#define asc_stl_lib_detail_precondition(expression, message) ((void)0)
#elif asc_stl_lib_detail_device_compilation()
#include <asc/std/__exception/terminate.h>
#define asc_stl_lib_detail_precondition(expression, message) \
    (static_cast<bool>(expression) ? (void)0 : ::asc::std::terminate())
#else
#include <cstdio>
#include <cstdlib>

namespace asc::detail {
[[noreturn]] inline void precondition_failed(const char* message, const char* file, int line) noexcept
{
    ::std::fprintf(stderr, "%s:%d: ASC-STL precondition failed: %s\n", file, line, message);
    ::std::abort();
}
}  // namespace asc::detail

#define asc_stl_lib_detail_precondition(expression, message) \
    (static_cast<bool>(expression) ? (void)0 : ::asc::detail::precondition_failed(message, __FILE__, __LINE__))
#endif

// Shared functions can be inlined into a SIMT VF in a CCE unit.
// An AICore TRAP in that VF fails code generation on dav-3510. Use the
// same observable fault and halt as the pure SIMT termination path.
// Keep this path available for APIs that always terminate on invalid input.
#if asc_stl_lib_detail_simd_compilation()
namespace asc::detail {
#if asc_stl_lib_detail_assertions_enabled
__host__ inline void shared_precondition_failed() noexcept
{
    ::asc::std::terminate();
}
#endif

__aicore__ inline void shared_precondition_failed() noexcept
{
    *reinterpret_cast<volatile unsigned char*>(-1) = 0;
    volatile int halt = 1;
    while (halt != 0) {
    }
}
}  // namespace asc::detail
#endif

#if asc_stl_lib_detail_assertions_enabled && asc_stl_lib_detail_simd_compilation()
#define asc_stl_lib_detail_shared_precondition(expression, message) \
    (static_cast<bool>(expression) ? (void)0 : ::asc::detail::shared_precondition_failed())
#else
#define asc_stl_lib_detail_shared_precondition(expression, message) asc_stl_lib_detail_precondition(expression, message)
#endif

#endif  // asc_stl_lib_guard_detail_precondition_h
