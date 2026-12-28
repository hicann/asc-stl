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

#ifndef asc_stl_lib_guard_test_cases_asc_std_version_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_version_simd_checks_h

#include <asc/std/version>
#include <asc/std/array>

namespace asc_stl_test_version {
asc_stl_lib_api void check_core_features()
{
    static_assert(asc_stl_lib_as_const == 201510L);
    static_assert(asc_stl_lib_bitops == 201907L);
    static_assert(asc_stl_lib_byte == 201603L);
    static_assert(asc_stl_lib_clamp == 201603L);
    static_assert(asc_stl_lib_constexpr_numeric == 201911L);
    static_assert(asc_stl_lib_endian == 201907L);
    static_assert(asc_stl_lib_exchange_function == 201304L);
    static_assert(asc_stl_lib_gcd_lcm == 201606L);
    static_assert(asc_stl_lib_int_pow2 == 202002L);
    static_assert(asc_stl_lib_integer_comparison_functions == 202002L);
    static_assert(asc_stl_lib_integer_sequence == 201304L);
    static_assert(asc_stl_lib_make_reverse_iterator == 201402L);
    static_assert(asc_stl_lib_raw_memory_algorithms == 201606L);
    static_assert(asc_stl_lib_robust_nonmodifying_seq_ops == 201304L);
    static_assert(asc_stl_lib_sample == 201603L);
    static_assert(asc_stl_lib_shift == 201806L);
    static_assert(asc_stl_lib_ssize == 201902L);
    static_assert(asc_stl_lib_to_address == 201711L);
    static_assert(asc_stl_lib_to_array == 201907L);
    static_assert(asc_stl_lib_to_underlying == 202102L);
    static_assert(asc_stl_lib_unreachable == 202202L);
}

asc_stl_lib_api void check_optional_features()
{
#if defined(asc_stl_lib_launder)
    static_assert(asc_stl_lib_launder == 201606L);
#endif
#if defined(asc_stl_lib_addressof_constexpr)
    static_assert(asc_stl_lib_addressof_constexpr == 201603L);
#endif
#if defined(asc_stl_lib_bit_cast)
    static_assert(asc_stl_lib_bit_cast == 201806L);
#endif
#if defined(asc_stl_lib_has_unique_object_representations)
    static_assert(asc_stl_lib_has_unique_object_representations == 201606L);
#endif
#if defined(asc_stl_lib_is_aggregate)
    static_assert(asc_stl_lib_is_aggregate == 201703L);
#endif
#if defined(asc_stl_lib_is_final)
    static_assert(asc_stl_lib_is_final == 201402L);
#endif
#if defined(asc_stl_lib_is_constant_evaluated)
    static_assert(asc_stl_lib_is_constant_evaluated == 201811L);
#endif
#if defined(asc_stl_lib_source_location)
    static_assert(asc_stl_lib_source_location == 201907L);
#endif
}

asc_stl_lib_api int check(int seed)
{
    check_core_features();
    check_optional_features();
    static_assert(asc_stl_lib_apply == 201603L);
    static_assert(asc_stl_lib_bool_constant == 201505L);
    static_assert(asc_stl_lib_bounded_array_traits == 201902L);
    static_assert(asc_stl_lib_integral_constant_callable == 201304L);
    static_assert(asc_stl_lib_invoke == 201411L);
    static_assert(asc_stl_lib_invoke_r == 202106L);
    static_assert(asc_stl_lib_is_invocable == 201703L);
    static_assert(asc_stl_lib_is_nothrow_convertible == 201806L);
    static_assert(asc_stl_lib_is_null_pointer == 201309L);
    static_assert(asc_stl_lib_is_scoped_enum == 202011L);
    static_assert(asc_stl_lib_is_swappable == 201603L);
    static_assert(asc_stl_lib_logical_traits == 201510L);
    static_assert(asc_stl_lib_make_from_tuple == 201606L);
    static_assert(asc_stl_lib_not_fn == 201603L);
    static_assert(asc_stl_lib_remove_cvref == 201711L);
    static_assert(asc_stl_lib_tuple_element_t == 201402L);
    static_assert(asc_stl_lib_tuples_by_type == 201304L);
    static_assert(asc_stl_lib_type_identity == 201806L);
    static_assert(asc_stl_lib_unwrap_ref == 201811L);
    static_assert(asc_stl_lib_void_t == 201411L);
#if asc_stl_lib_detail_device_compilation() && defined(asc_stl_lib_source_location)
#error The full source_location feature must not be advertised on the device
#endif
    int source[] = {seed, -seed};
    const auto copy = asc::std::to_array(source);
    return asc_stl_lib_to_array == 201907L && copy.size() == 2 && copy[1] == -seed ? 0 : 1;
}
}  // namespace asc_stl_test_version

#endif  // asc_stl_lib_guard_test_cases_asc_std_version_simd_checks_h
