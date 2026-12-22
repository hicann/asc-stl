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

#ifndef asc_stl_lib_guard_std_detail_tuple_ignore_h
#define asc_stl_lib_guard_std_detail_tuple_ignore_h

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

// Deliberately assignment-only. The dev tree additionally carries a variadic
// constructor so ignore can double as a value placeholder in structured
// bindings; the registered product surface only consumes ignore as a tie()
// assignment sink, and a single constexpr object with no user-provided
// constructors stays trivially usable in constant expressions on host and
// device alike.
struct __ignore_t {
    template <class T>
    CANN_ASC_STL_API constexpr const __ignore_t& operator=(T&&) const noexcept
    {
        return *this;
    }
};
inline constexpr __ignore_t ignore{};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_tuple_ignore_h
