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

#ifndef asc_stl_lib_guard_detail_builtin_h
#define asc_stl_lib_guard_detail_builtin_h

#if defined(__has_builtin)
#define asc_stl_lib_detail_has_builtin(builtin) __has_builtin(builtin)
#else
#define asc_stl_lib_detail_has_builtin(builtin) 0
#endif

// Portable trap. All compiler builtins used by the library must be routed
// through this module, never called bare at the use site (bare calls break
// the MSVC syntax-compatibility story promised by the other detail headers).
// MSVC has no __builtin_trap; __fastfail is its intrinsic equivalent and a
// plain abort() is the last-resort hosted fallback.
#if asc_stl_lib_detail_has_builtin(__builtin_trap) || defined(__GNUC__) || defined(__clang__)
#define asc_stl_lib_detail_builtin_trap() __builtin_trap()
#elif defined(_MSC_VER)
#include <intrin.h>
#define asc_stl_lib_detail_builtin_trap() __fastfail(0)
#else
extern "C" void abort();
#define asc_stl_lib_detail_builtin_trap() abort()
#endif

// A violated precondition need not report a Device error. In particular, CCE
// can lower a trap to an unavailable Host abort symbol. This marker retains
// rejection during constant evaluation without adding that runtime call.
#if asc_stl_lib_detail_has_builtin(__builtin_unreachable) || defined(__GNUC__) || defined(__clang__)
#define asc_stl_lib_detail_builtin_assume_unreachable() __builtin_unreachable()
#elif defined(_MSC_VER)
#define asc_stl_lib_detail_builtin_assume_unreachable() __assume(0)
#else
#define asc_stl_lib_detail_builtin_assume_unreachable() asc_stl_lib_detail_builtin_trap()
#endif

#if asc_stl_lib_detail_has_builtin(__builtin_trap) || defined(__GNUC__)
#define asc_stl_lib_detail_builtin_unreachable() \
    do {                                         \
        asc_stl_lib_detail_builtin_trap();       \
        __builtin_unreachable();                 \
    } while (false)
#else
// Placeholder fallback only: on targets without a trap builtin the marker
// degrades to a spin loop. Production backends (GCC/Clang/CCE) all take the
// trap branch above; treat this arm as a syntax-compatibility stub, not as
// an observable failure strategy - an AI Core kernel reaching it would hang
// its core instead of reporting a fault.
#define asc_stl_lib_detail_builtin_unreachable() \
    do {                                         \
        for (;;) {                               \
        }                                        \
    } while (false)
#endif

#if asc_stl_lib_detail_has_builtin(__builtin_FILE) || defined(__GNUC__)
#define asc_stl_lib_detail_builtin_file() __builtin_FILE()
#else
#define asc_stl_lib_detail_builtin_file() __FILE__
#endif

#if asc_stl_lib_detail_has_builtin(__builtin_FUNCTION) || defined(__GNUC__)
#define asc_stl_lib_detail_builtin_function() __builtin_FUNCTION()
#else
#define asc_stl_lib_detail_builtin_function() ""
#endif

#if asc_stl_lib_detail_has_builtin(__builtin_LINE) || defined(__GNUC__)
#define asc_stl_lib_detail_builtin_line() __builtin_LINE()
#else
#define asc_stl_lib_detail_builtin_line() __LINE__
#endif

#if asc_stl_lib_detail_has_builtin(__builtin_COLUMN)
#define asc_stl_lib_detail_builtin_column() __builtin_COLUMN()
#else
#define asc_stl_lib_detail_builtin_column() 0
#endif

#endif  // asc_stl_lib_guard_detail_builtin_h
