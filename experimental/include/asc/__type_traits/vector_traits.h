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

#ifndef asc_stl_lib_experimental_type_traits_vector_traits_h
#define asc_stl_lib_experimental_type_traits_vector_traits_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "../__detail/address_space.h"
#include <asc/numeric_types>
#include <asc/std/cstdint>

namespace asc {

template <class T>
class vector_value;

namespace detail {

template <class T>
inline constexpr bool register_value = false;
template <class T>
inline constexpr bool register_value<vector_value<T>> = true;

}  // namespace detail

template <class T>
inline constexpr bool is_vector_value_v = detail::register_value<detail::bare_type<T>>;

template <class V>
struct vector_traits {};
template <class V>
struct vector_traits<const V> : vector_traits<V> {};
template <class V>
struct vector_traits<volatile V> : vector_traits<V> {};
template <class V>
struct vector_traits<const volatile V> : vector_traits<V> {};

template <class T>
struct vector_traits<vector_value<T>> {
    using value_type = T;
};

// Both FP4x2 formats pack two four-bit encodings into one byte.
// value_type carries one component encoding. fixed_size counts logical components.
template <>
struct vector_traits<float4_e1m2x2> {
    using value_type = asc::std::uint8_t;
    static constexpr unsigned fixed_size = 2;
};
template <>
struct vector_traits<float4_e2m1x2> : vector_traits<float4_e1m2x2> {};
template <>
struct vector_traits<int4x2> {
    using value_type = int4;
    static constexpr unsigned fixed_size = 2;
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_type_traits_vector_traits_h
