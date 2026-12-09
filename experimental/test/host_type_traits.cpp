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

#include <asc/type_traits>
#include <asc/numeric_types>

#ifndef asc_stl_lib_experimental_type_traits
#error "Expected the experimental <asc/type_traits>"
#endif

#include "type_traits_contract.h"

static_assert(!asc::is_address_space_qualified_v<int*>);
static_assert(!asc::is_address_space_qualified_v<int* const&>);
static_assert(asc::is_low_precision_v<const asc::int4>);
static_assert(asc::is_low_precision_v<asc::float8_e8m0>);
static_assert(asc::is_extended_floating_point_v<const asc::hifloat8>);
static_assert(!asc::is_extended_floating_point_v<asc::float8_e8m0>);
static_assert(asc::is_packed_numeric_v<const asc::float4_e2m1x2>);
static_assert(asc::is_packed_numeric_v<asc::int4x2>);
static_assert(!asc::is_packed_numeric_v<asc::int4>);
static_assert(!asc::is_low_precision_v<float> && !asc::is_bitwise_comparable_v<float>);
static_assert(asc::is_bitwise_comparable_v<const unsigned>);

static_assert(asc::is_vector_value_v<const asc::vector_value<float>&>);
static_assert(!asc::is_vector_value_v<asc::float4_e1m2x2>);
static_assert(asc::std::is_same_v<asc::vector_traits<asc::vector_value<float>>::value_type, float>);
static_assert(asc::vector_traits<asc::int4x2>::fixed_size == 2);
static_assert(asc::std::is_same_v<asc::vector_traits<asc::int4x2>::value_type, asc::int4>);

namespace {

template <class Packed>
constexpr bool check_fp4x2_packing()
{
    static_assert(sizeof(Packed) == 1);
    static_assert(asc::vector_traits<const Packed>::fixed_size == 2);
    static_assert(asc::std::is_same_v<typename asc::vector_traits<Packed>::value_type, asc::std::uint8_t>);

    constexpr auto packed = asc::pack_elements<Packed>(0x3, 0xc);
    return asc::to_bits(packed) == 0xc3 && asc::unpack_element(packed, 0) == 0x3 &&
        asc::unpack_element(packed, 1) == 0xc;
}

static_assert(check_fp4x2_packing<asc::float4_e1m2x2>());
static_assert(check_fp4x2_packing<asc::float4_e2m1x2>());

}  // namespace

int main()
{}
