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

#ifndef asc_stl_lib_experimental_detail_integer_h
#define asc_stl_lib_experimental_detail_integer_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/std/type_traits>

namespace asc::detail {

template <class T>
inline constexpr bool standard_integer = asc::std::is_same_v<T, signed char> || asc::std::is_same_v<T, unsigned char> ||
    asc::std::is_same_v<T, short> || asc::std::is_same_v<T, unsigned short> || asc::std::is_same_v<T, int> ||
    asc::std::is_same_v<T, unsigned> || asc::std::is_same_v<T, long> || asc::std::is_same_v<T, unsigned long> ||
    asc::std::is_same_v<T, long long> || asc::std::is_same_v<T, unsigned long long>;

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_detail_integer_h
