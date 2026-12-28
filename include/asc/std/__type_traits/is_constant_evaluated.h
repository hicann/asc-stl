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

#ifndef asc_stl_lib_guard_std_detail_type_traits_is_constant_evaluated_h
#define asc_stl_lib_guard_std_detail_type_traits_is_constant_evaluated_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__version/features.h>

asc_stl_lib_begin_namespace

asc_stl_lib_nodiscard asc_stl_lib_api constexpr bool is_constant_evaluated() noexcept
{
#if defined(asc_stl_lib_detail_builtin_is_constant_evaluated)
    return asc_stl_lib_detail_builtin_is_constant_evaluated();
#else
    return false;
#endif
}

// Conservative variant for call sites where assuming constant evaluation is the
// safe default: when the compiler has no way to tell, assume we are in a
// constant-evaluated context.
asc_stl_lib_nodiscard asc_stl_lib_api constexpr bool __default_is_constant_evaluated() noexcept
{
#if defined(asc_stl_lib_detail_builtin_is_constant_evaluated)
    return asc_stl_lib_detail_builtin_is_constant_evaluated();
#else
    return true;
#endif
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_type_traits_is_constant_evaluated_h
