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

#ifndef asc_stl_lib_guard_std_detail_cerrno_portable_constants_h
#define asc_stl_lib_guard_std_detail_cerrno_portable_constants_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#include <cerrno>
#else
// Frozen product ABI on device: EDOM/EILSEQ/ERANGE are the fixed constants
// 33/84/34 (registered errno contract; note these are the glibc values --
// MSVC spells EILSEQ 42 and macOS 92). A toolchain that predefined one of
// them with a different value would silently steal the #ifndef guards and
// drift off the frozen ABI, so a conflicting predefinition is a hard error.
#if defined(EDOM) && EDOM != 33
#error "predefined EDOM conflicts with the frozen ASC-STL device ABI value 33"
#endif
#if defined(EILSEQ) && EILSEQ != 84
#error "predefined EILSEQ conflicts with the frozen ASC-STL device ABI value 84"
#endif
#if defined(ERANGE) && ERANGE != 34
#error "predefined ERANGE conflicts with the frozen ASC-STL device ABI value 34"
#endif
#ifndef EDOM
#define EDOM 33
#endif
#ifndef EILSEQ
#define EILSEQ 84
#endif
#ifndef ERANGE
#define ERANGE 34
#endif
#endif

#endif  // asc_stl_lib_guard_std_detail_cerrno_portable_constants_h
