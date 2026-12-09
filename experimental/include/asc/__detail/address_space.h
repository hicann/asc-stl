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

#ifndef asc_stl_lib_experimental_detail_address_space_h
#define asc_stl_lib_experimental_detail_address_space_h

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

enum class address_kind { unknown, gm, ub };

template <class T>
inline constexpr address_kind address_kind_v = address_kind::unknown;

// The CCE Host pass ignores the GM type qualifier.
#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__)

template <class T>
inline constexpr address_kind address_kind_v<__gm__ T*> = address_kind::gm;

template <class T>
inline constexpr address_kind address_kind_v<__ubuf__ T*> = address_kind::ub;

#endif

template <class T>
using bare_type = asc::std::remove_cv_t<asc::std::remove_reference_t<T>>;

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_detail_address_space_h
