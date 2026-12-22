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

#ifndef asc_stl_lib_guard_std_detail_utility_in_place_h
#define asc_stl_lib_guard_std_detail_utility_in_place_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/cstddef>

CANN_ASC_STL_BEGIN_NAMESPACE

struct in_place_t {
    explicit in_place_t() = default;
};
inline constexpr in_place_t in_place{};
template <class T>
struct in_place_type_t {
    explicit in_place_type_t() = default;
};
template <class T>
inline constexpr in_place_type_t<T> in_place_type{};
template <size_t I>
struct in_place_index_t {
    explicit in_place_index_t() = default;
};
template <size_t I>
inline constexpr in_place_index_t<I> in_place_index{};

template <class T>
inline constexpr bool __is_asc_std_inplace_type_v = false;
template <class T>
inline constexpr bool __is_asc_std_inplace_type_v<in_place_type_t<T>> = true;

template <class T>
inline constexpr bool __is_asc_std_inplace_index_v = false;
template <size_t I>
inline constexpr bool __is_asc_std_inplace_index_v<in_place_index_t<I>> = true;

CANN_ASC_STL_END_NAMESPACE

// ASC-STL extension: construct an object from a callable/factory result.
namespace asc {

struct in_place_from_t {
    explicit in_place_from_t() = default;
};
inline constexpr in_place_from_t in_place_from{};

template <class T>
struct in_place_from_type_t {
    explicit in_place_from_type_t() = default;
};
template <class T>
inline constexpr in_place_from_type_t<T> in_place_from_type{};

}  // namespace asc

#endif  // asc_stl_lib_guard_std_detail_utility_in_place_h
