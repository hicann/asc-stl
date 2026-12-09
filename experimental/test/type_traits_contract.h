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

#ifndef asc_stl_lib_experimental_test_type_traits_contract_h
#define asc_stl_lib_experimental_test_type_traits_contract_h

#include <asc/type_traits>
#include <asc/std/array>
#include <asc/std/cstdint>

namespace asc_stl_experimental_type_traits_test {

struct TwoWords {
    unsigned first;
    unsigned second;
};

struct Padded {
    char first;
    unsigned second;
};

struct NineWords {
    unsigned a, b, c, d, e, f, g, h, i;
};

struct CustomFloat {};
struct CustomComparison {
    float value;
};
struct NonTrivialAssignment {
    unsigned value;
    NonTrivialAssignment& operator=(const NonTrivialAssignment&);
};

template <class V, class = void>
inline constexpr bool has_scalar_type = false;
template <class V>
inline constexpr bool has_scalar_type<V, asc::std::void_t<asc::scalar_type_t<V>>> = true;

template <class V, class Scalar, asc::std::size_t N, bool ExtendedFloat = false>
inline constexpr bool vector_contract = asc::is_vector_type<const V>::value &&
    asc::vector_size<volatile V>::value == N && asc::is_extended_fp_vector_type<V>::value == ExtendedFloat &&
    asc::std::is_same_v<asc::scalar_type_t<const volatile V>, Scalar> &&
    asc::std::is_same_v<asc::vector_type_t<Scalar, N>, V> && asc::has_vector_type<Scalar, N>::value;

}  // namespace asc_stl_experimental_type_traits_test

namespace asc {

template <>
inline constexpr bool is_floating_point_v<asc_stl_experimental_type_traits_test::CustomFloat> = true;
template <>
inline constexpr bool is_bitwise_comparable_v<asc_stl_experimental_type_traits_test::CustomComparison> = true;

}  // namespace asc

namespace asc_stl_experimental_type_traits_test {

static_assert(!asc::std::is_floating_point_v<asc::float16>);
static_assert(asc::is_floating_point<float>::value && asc::is_floating_point_v<const asc::float16>);
static_assert(asc::is_floating_point_v<asc::float8_e8m0> && !asc::is_extended_floating_point_v<asc::float8_e8m0>);
static_assert(!asc::is_floating_point_v<float&> && !asc::is_floating_point_v<asc::int4>);
static_assert(asc::is_floating_point<CustomFloat>::value && !asc::is_floating_point_v<const CustomFloat>);

static_assert(asc::is_bitwise_comparable_v<unsigned>);
static_assert(asc::is_bitwise_comparable<const volatile unsigned>::value);
static_assert(!asc::is_bitwise_comparable_v<unsigned&> && !asc::is_bitwise_comparable_v<const unsigned&>);
static_assert(asc::is_bitwise_comparable_v<bool> == asc::std::has_unique_object_representations_v<bool>);
static_assert(asc::is_bitwise_comparable_v<TwoWords> && !asc::is_bitwise_comparable_v<Padded>);
static_assert(!asc::is_bitwise_comparable_v<NineWords> && !asc::is_bitwise_comparable_v<asc::float16>);
static_assert(asc::is_bitwise_comparable_v<const unsigned[]>);
static_assert(asc::is_bitwise_comparable_v<asc::std::array<unsigned, 2>>);
static_assert(asc::is_bitwise_comparable_v<asc::std::pair<unsigned, unsigned>>);
static_assert(!asc::is_bitwise_comparable_v<asc::std::pair<char, unsigned>>);
static_assert(asc::is_bitwise_comparable_v<asc::std::tuple<unsigned, unsigned>>);
static_assert(!asc::is_bitwise_comparable_v<asc::std::tuple<float, unsigned>>);
static_assert(!asc::is_bitwise_comparable_v<asc::std::complex<float>>);
static_assert(asc::is_bitwise_comparable<const volatile CustomComparison>::value);
static_assert(!asc::is_bitwise_comparable_v<CustomComparison[2]>);

static_assert(asc::std::is_trivially_copyable_v<asc::float16>);
static_assert(asc::std::is_aggregate_v<NonTrivialAssignment>);
static_assert(!asc::std::is_trivially_copyable_v<NonTrivialAssignment>);

static_assert(!asc::is_vector_type_v<int> && !asc::is_extended_fp_vector_type_v<int>);
static_assert(!has_scalar_type<int> && asc::vector_size_v<int> == 0);
static_assert(asc::std::is_same_v<asc::vector_type_t<double, 2>, void> && !asc::has_vector_type_v<double, 2>);
static_assert(asc::std::is_same_v<asc::vector_type_t<int*, 4>, void> && !asc::has_vector_type_v<int*, 4>);
static_assert(asc::std::is_same_v<asc::vector_type_t<void, 4>, void> && !asc::has_vector_type_v<void, 4>);
static_assert(!asc::is_vector_type_v<asc::vector_value<float>> && asc::is_vector_value_v<asc::vector_value<float>>);
static_assert(!asc::is_vector_type_v<asc::int4x2> && asc::is_packed_numeric_v<asc::int4x2>);

#if (CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && !defined(__NPU_ARCH__)) || \
    (CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510)
#define asc_stl_lib_experimental_test_vector_family(Prefix, Scalar) \
    static_assert(vector_contract<Prefix##2, Scalar, 2>);          \
    static_assert(vector_contract<Prefix##4, Scalar, 4>);          \
    static_assert(!asc::has_vector_type_v<Scalar, 1> && !asc::has_vector_type_v<Scalar, 3>)

asc_stl_lib_experimental_test_vector_family(::char, asc::std::int8_t);
asc_stl_lib_experimental_test_vector_family(::uchar, asc::std::uint8_t);
asc_stl_lib_experimental_test_vector_family(::short, asc::std::int16_t);
asc_stl_lib_experimental_test_vector_family(::ushort, asc::std::uint16_t);
asc_stl_lib_experimental_test_vector_family(::int, asc::std::int32_t);
asc_stl_lib_experimental_test_vector_family(::uint, asc::std::uint32_t);
asc_stl_lib_experimental_test_vector_family(::long, long);
asc_stl_lib_experimental_test_vector_family(::ulong, unsigned long);
asc_stl_lib_experimental_test_vector_family(::longlong, long long);
asc_stl_lib_experimental_test_vector_family(::ulonglong, unsigned long long);
asc_stl_lib_experimental_test_vector_family(::float, float);
#undef asc_stl_lib_experimental_test_vector_family

static_assert(vector_contract<::half2, ::half, 2, true>);
static_assert(asc::is_floating_point_v<::half> && !asc::is_floating_point_v<::half2>);
static_assert(asc::std::is_trivially_copyable_v<::half2> && !asc::is_bitwise_comparable_v<::half2>);
static_assert(asc::std::is_same_v<asc::vector_type_t<asc::std::int8_t, 3>, void>);
static_assert(asc::is_vector_type_v<::dim3> && asc::vector_size_v<::dim3> == 3);
static_assert(asc::std::is_same_v<asc::scalar_type_t<::dim3>, unsigned int>);
static_assert(!asc::is_vector_type_v<::int4&> && !has_scalar_type<::int4&>);
static_assert(asc::std::is_same_v<asc::vector_type_t<::half, 4>, void> && !asc::has_vector_type_v<::half, 4>);
static_assert(!asc::has_vector_type_v<const ::half, 2>);
#endif

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
static_assert(vector_contract<::bfloat16x2_t, ::bfloat16_t, 2, true>);
static_assert(vector_contract<::hifloat8x2_t, ::hifloat8_t, 2, true>);
static_assert(vector_contract<::float8_e4m3x2_t, ::float8_e4m3_t, 2, true>);
static_assert(vector_contract<::float8_e5m2x2_t, ::float8_e5m2_t, 2, true>);
static_assert(!asc::has_vector_type_v<::float8_e4m3_t, 4>);
static_assert(!asc::is_bitwise_comparable_v<::int4> && asc::std::is_trivially_copyable_v<::int4>);
#elif CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && !defined(__NPU_ARCH__)
static_assert(!asc::is_floating_point_v<::bfloat16_t> && !asc::is_vector_type_v<::bfloat16x2_t>);
static_assert(!has_scalar_type<::bfloat16x2_t> && !asc::has_vector_type_v<::bfloat16_t, 2>);
#endif

}  // namespace asc_stl_experimental_type_traits_test

#endif  // asc_stl_lib_experimental_test_type_traits_contract_h
