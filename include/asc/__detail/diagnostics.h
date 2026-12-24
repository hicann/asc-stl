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

#ifndef asc_stl_lib_guard_detail_diagnostics_h
#define asc_stl_lib_guard_detail_diagnostics_h

#define asc_stl_lib_detail_pragma_impl(value) _Pragma(#value)
#define asc_stl_lib_detail_pragma(value) asc_stl_lib_detail_pragma_impl(value)

#if defined(__clang__)
#define asc_stl_lib_detail_diagnostic_push() asc_stl_lib_detail_pragma(clang diagnostic push)
#define asc_stl_lib_detail_diagnostic_pop() asc_stl_lib_detail_pragma(clang diagnostic pop)
#define asc_stl_lib_detail_diagnostic_ignore(option) asc_stl_lib_detail_pragma(clang diagnostic ignored option)
#elif defined(__GNUC__)
#define asc_stl_lib_detail_diagnostic_push() asc_stl_lib_detail_pragma(GCC diagnostic push)
#define asc_stl_lib_detail_diagnostic_pop() asc_stl_lib_detail_pragma(GCC diagnostic pop)
#define asc_stl_lib_detail_diagnostic_ignore(option) asc_stl_lib_detail_pragma(GCC diagnostic ignored option)
#else
// MSVC (and any unknown compiler): diagnostic push/pop degrade to no-ops.
// MSVC is detected but not a supported target (see the note in <asc/__config>),
// so a #pragma warning(...) mapping is intentionally NOT provided here; the
// IGNORE arguments in supported builds are GCC/clang spelling anyway.
#define asc_stl_lib_detail_diagnostic_push()
#define asc_stl_lib_detail_diagnostic_pop()
#define asc_stl_lib_detail_diagnostic_ignore(option)
#endif

#endif  // asc_stl_lib_guard_detail_diagnostics_h
