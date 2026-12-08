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

#ifndef asc_stl_lib_experimental_detail_tuple_access_h
#define asc_stl_lib_experimental_detail_tuple_access_h

#include "compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/tuple>

namespace asc::detail {
namespace tuple_access {

using asc::std::get;

template <asc::std::size_t I, class Tuple>
asc_stl_lib_experimental_host_device constexpr auto tuple_item(Tuple&& value) noexcept(
    noexcept(get<I>(static_cast<Tuple&&>(value)))) -> decltype(get<I>(static_cast<Tuple&&>(value)))
{
    return get<I>(static_cast<Tuple&&>(value));
}

}  // namespace tuple_access

using tuple_access::tuple_item;

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_detail_tuple_access_h
