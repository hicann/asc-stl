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

#ifndef asc_stl_lib_guard_std_detail_exception_terminate_h
#define asc_stl_lib_guard_std_detail_exception_terminate_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

// The Host exception header may declare Host-only placement delete. It
// interferes with placement new in the AI Core pass of a mixed translation unit.
#if !defined(__CCE_AICORE__)
#include <exception>
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

// Host submission invokes the installed terminate handler. Device execution
// uses the target's fail-fast instruction path without a debug-header dependency.
#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-noreturn"
#endif

#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#if defined(__CCE_AICORE__)
__host__ void terminate() noexcept;
#else
CANN_ASC_STL_NORETURN __host__ CANN_ASC_STL_DETAIL_VISIBILITY_HIDDEN inline void terminate() noexcept
{
    ::std::terminate();
}
#endif

CANN_ASC_STL_NORETURN __aicore__ CANN_ASC_STL_DETAIL_VISIBILITY_HIDDEN inline void terminate() noexcept
{
#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
    // The supported pure-SIMT backend lowers builtin traps to an uncallable
    // abort symbol. A volatile invalid-address write emits the device fault.
    *reinterpret_cast<volatile unsigned char*>(-1) = 0;
#else
    trap();
#endif
    // BiSheng may discard even the fault when it proves that a kernel never
    // returns. Keep the fallback condition observable to its optimizer.
    volatile int __halt = 1;
    while (__halt != 0) {
    }
}
#else
CANN_ASC_STL_NORETURN CANN_ASC_STL_API void terminate() noexcept
{
    ::std::terminate();
}
#endif

#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#pragma clang diagnostic pop
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_exception_terminate_h
