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

#ifndef asc_stl_lib_experimental_type_traits_vector_type_h
#define asc_stl_lib_experimental_type_traits_vector_type_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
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
#define asc_stl_lib_experimental_short_vector_type(Scalar, Count, Vector) \
    template <>                                                           \
    struct native_vector_for<Scalar, Count> {                             \
        using type = Vector;                                              \
    }

#define asc_stl_lib_experimental_short_vector_family(Scalar, Prefix)  \
    asc_stl_lib_experimental_short_vector_type(Scalar, 2, Prefix##2); \
    asc_stl_lib_experimental_short_vector_type(Scalar, 4, Prefix##4)

#if (asc_stl_lib_detail_simd_compilation() && !defined(__NPU_ARCH__)) || \
    (asc_stl_lib_detail_device_compilation() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510)
asc_stl_lib_experimental_short_vector_family(asc::std::int8_t, ::char);
asc_stl_lib_experimental_short_vector_family(asc::std::uint8_t, ::uchar);
asc_stl_lib_experimental_short_vector_family(asc::std::int16_t, ::short);
asc_stl_lib_experimental_short_vector_family(asc::std::uint16_t, ::ushort);
asc_stl_lib_experimental_short_vector_family(asc::std::int32_t, ::int);
asc_stl_lib_experimental_short_vector_family(asc::std::uint32_t, ::uint);
asc_stl_lib_experimental_short_vector_family(long, ::long);
asc_stl_lib_experimental_short_vector_family(unsigned long, ::ulong);
asc_stl_lib_experimental_short_vector_family(long long, ::longlong);
asc_stl_lib_experimental_short_vector_family(unsigned long long, ::ulonglong);
asc_stl_lib_experimental_short_vector_family(float, ::float);
asc_stl_lib_experimental_short_vector_type(::half, 2, ::half2);
#endif

#if asc_stl_lib_detail_device_compilation() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
asc_stl_lib_experimental_short_vector_type(::bfloat16_t, 2, ::bfloat16x2_t);
asc_stl_lib_experimental_short_vector_type(::hifloat8_t, 2, ::hifloat8x2_t);
asc_stl_lib_experimental_short_vector_type(::float8_e4m3_t, 2, ::float8_e4m3x2_t);
asc_stl_lib_experimental_short_vector_type(::float8_e5m2_t, 2, ::float8_e5m2x2_t);
#endif

#undef asc_stl_lib_experimental_short_vector_family
#undef asc_stl_lib_experimental_short_vector_type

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

#endif  // asc_stl_lib_experimental_type_traits_vector_type_h
