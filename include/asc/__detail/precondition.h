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

#if !defined(CANN_ASC_STL_DETAIL_ENABLE_DEBUG_MODE) && (defined(_DEBUG) || defined(DEBUG))
#define CANN_ASC_STL_DETAIL_ENABLE_DEBUG_MODE
#endif

// Select the current compilation pass. Do not define user switches or depend on
// the assert macro: <asc/std/cassert> may be included again with a new NDEBUG.
#if defined(ASC_ENABLE_ASSERTIONS) || defined(CANN_ASC_STL_DETAIL_ENABLE_DEBUG_MODE) ||    \
    (CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(ASC_ENABLE_DEVICE_ASSERTIONS)) || \
    (!CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(ASC_ENABLE_HOST_ASSERTIONS))
#define CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED 1
#else
#define CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED 0
#endif

#if !CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED
#define CANN_ASC_STL_DETAIL_PRECONDITION(expression, message) ((void)0)
#elif CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#include <asc/std/__exception/terminate.h>
#define CANN_ASC_STL_DETAIL_PRECONDITION(expression, message) \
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

#define CANN_ASC_STL_DETAIL_PRECONDITION(expression, message) \
    (static_cast<bool>(expression) ? (void)0 : ::asc::detail::precondition_failed(message, __FILE__, __LINE__))
#endif

// Shared functions can be inlined into a SIMT VF in a CCE unit.
// An AICore TRAP in that VF fails code generation on dav-3510. Use the
// same observable fault and halt as the pure SIMT termination path.
// Keep this path available for APIs that always terminate on invalid input.
#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
namespace asc::detail {
#if CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED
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

#if CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED && CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
#define CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(expression, message) \
    (static_cast<bool>(expression) ? (void)0 : ::asc::detail::shared_precondition_failed())
#else
#define CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(expression, message) \
    CANN_ASC_STL_DETAIL_PRECONDITION(expression, message)
#endif

#endif  // asc_stl_lib_guard_detail_precondition_h
