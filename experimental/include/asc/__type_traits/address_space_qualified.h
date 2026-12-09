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

#ifndef asc_stl_lib_experimental_type_traits_address_space_qualified_h
#define asc_stl_lib_experimental_type_traits_address_space_qualified_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "../__detail/address_space.h"

namespace asc {

template <class T>
struct is_address_space_qualified
    : asc::std::bool_constant<detail::address_kind_v<detail::bare_type<T>> != detail::address_kind::unknown> {};
template <class T>
inline constexpr bool is_address_space_qualified_v = is_address_space_qualified<T>::value;

}  // namespace asc

#endif  // asc_stl_lib_experimental_type_traits_address_space_qualified_h
