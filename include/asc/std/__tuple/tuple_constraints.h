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

#ifndef asc_stl_lib_guard_std_detail_tuple_tuple_constraints_h
#define asc_stl_lib_guard_std_detail_tuple_tuple_constraints_h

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

// This header deliberately exports nothing. The former constraint primitives
// (__tuple_constructible/__tuple_convertible/__tuple_assignable and the
// __pair_*_v set) had no consumers: the tuple constructor face applies its
// per-element enable_if constraints directly in tuple.h / tuple_leaf.h. The
// file itself is retained because the frozen test assets still include it.

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_tuple_tuple_constraints_h
