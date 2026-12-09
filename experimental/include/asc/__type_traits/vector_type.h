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

#ifndef CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_TYPE_H
#define CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_TYPE_H

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/std/cstdint>
#include <asc/std/type_traits>

namespace asc {

namespace detail {

template <class T, asc::std::size_t N>
struct native_vector_for {
    using type = void;
};

// Provide scalar-and-count lookup for the supported short vector types.
#define CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(Scalar, Count, Vector) \
    template <>                                                         \
    struct native_vector_for<Scalar, Count> {                             \
        using type = Vector;                                              \
    }

#define CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(Scalar, Prefix) \
    CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(Scalar, 2, Prefix##2); \
    CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(Scalar, 4, Prefix##4)

#if (CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && !defined(__NPU_ARCH__)) || \
    (CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510)
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::int8_t, ::char);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::uint8_t, ::uchar);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::int16_t, ::short);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::uint16_t, ::ushort);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::int32_t, ::int);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(asc::std::uint32_t, ::uint);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(long, ::long);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(unsigned long, ::ulong);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(long long, ::longlong);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(unsigned long long, ::ulonglong);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY(float, ::float);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(::half, 2, ::half2);
#endif

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(::bfloat16_t, 2, ::bfloat16x2_t);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(::hifloat8_t, 2, ::hifloat8x2_t);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(::float8_e4m3_t, 2, ::float8_e4m3x2_t);
CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE(::float8_e5m2_t, 2, ::float8_e5m2x2_t);
#endif

#undef CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_FAMILY
#undef CANN_ASC_STL_EXPERIMENTAL_SHORT_VECTOR_TYPE

}  // namespace detail

template <class T, asc::std::size_t N>
struct vector_type : detail::native_vector_for<T, N> {};
template <class T, asc::std::size_t N>
using vector_type_t = typename vector_type<T, N>::type;

template <class T, asc::std::size_t N>
inline constexpr bool has_vector_type_v = !asc::std::is_same_v<vector_type_t<T, N>, void>;
template <class T, asc::std::size_t N>
using has_vector_type = asc::std::bool_constant<has_vector_type_v<T, N>>;

}  // namespace asc

#endif  // CANN_ASC_STL_EXPERIMENTAL_TYPE_TRAITS_VECTOR_TYPE_H
