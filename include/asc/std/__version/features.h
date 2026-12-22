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

#ifndef asc_stl_lib_guard_std_detail_version_features_h
#define asc_stl_lib_guard_std_detail_version_features_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

// Public ISO-equivalent feature tests: __cpp_lib_x -> asc_stl_lib_x.
// Values describe asc::std in this translation unit, including real backports.
// A partial facility has no version macro. See the version API's feature table
// for revision requirements and reasons for withholding newer/partial features.
#define asc_stl_lib_apply 201603L
#define asc_stl_lib_as_const 201510L
#define asc_stl_lib_bitops 201907L
#define asc_stl_lib_bool_constant 201505L
#define asc_stl_lib_bounded_array_traits 201902L
#define asc_stl_lib_byte 201603L
#define asc_stl_lib_clamp 201603L
#define asc_stl_lib_constexpr_numeric 201911L
#define asc_stl_lib_endian 201907L
#define asc_stl_lib_exchange_function 201304L
#define asc_stl_lib_gcd_lcm 201606L
#define asc_stl_lib_int_pow2 202002L
#define asc_stl_lib_integer_comparison_functions 202002L
#define asc_stl_lib_integer_sequence 201304L
#define asc_stl_lib_integral_constant_callable 201304L
#define asc_stl_lib_invoke 201411L
#define asc_stl_lib_invoke_r 202106L
#define asc_stl_lib_is_invocable 201703L
#define asc_stl_lib_is_nothrow_convertible 201806L
#define asc_stl_lib_is_null_pointer 201309L
#define asc_stl_lib_is_scoped_enum 202011L
#define asc_stl_lib_is_swappable 201603L
#define asc_stl_lib_logical_traits 201510L
#define asc_stl_lib_make_from_tuple 201606L
#define asc_stl_lib_make_reverse_iterator 201402L
#define asc_stl_lib_not_fn 201603L
#define asc_stl_lib_raw_memory_algorithms 201606L
#define asc_stl_lib_remove_cvref 201711L
#define asc_stl_lib_robust_nonmodifying_seq_ops 201304L
#define asc_stl_lib_sample 201603L
#define asc_stl_lib_shift 201806L
#define asc_stl_lib_ssize 201902L
#define asc_stl_lib_to_address 201711L
#define asc_stl_lib_to_array 201907L
#define asc_stl_lib_to_underlying 202102L
#define asc_stl_lib_tuple_element_t 201402L
#define asc_stl_lib_tuples_by_type 201304L
#define asc_stl_lib_type_identity 201806L
#define asc_stl_lib_unreachable 202202L
#define asc_stl_lib_unwrap_ref 201811L
#define asc_stl_lib_void_t 201411L

// Compiler-dependent features use the same decisions as their implementation.
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_launder) || defined(__GNUC__)
#define asc_stl_lib_launder 201606L
#endif

#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_addressof) || defined(__GNUC__)
#define asc_stl_lib_addressof_constexpr 201603L
#endif

#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_bit_cast)
#define CANN_ASC_STL_DETAIL_BUILTIN_BIT_CAST(...) __builtin_bit_cast(__VA_ARGS__)
#endif
#if defined(CANN_ASC_STL_DETAIL_BUILTIN_BIT_CAST)
#define CANN_ASC_STL_DETAIL_CONSTEXPR_BIT_CAST constexpr
#define CANN_ASC_STL_DETAIL_HAS_CONSTEXPR_BIT_CAST() 1
#define asc_stl_lib_bit_cast 201806L
#else
#define CANN_ASC_STL_DETAIL_CONSTEXPR_BIT_CAST
#define CANN_ASC_STL_DETAIL_HAS_CONSTEXPR_BIT_CAST() 0
#endif

#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__has_unique_object_representations)
#define asc_stl_lib_has_unique_object_representations 201606L
#endif
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__is_aggregate)
#define asc_stl_lib_is_aggregate 201703L
#endif
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__is_final)
#define asc_stl_lib_is_final 201402L
#endif

#ifndef CANN_ASC_STL_DETAIL_BUILTIN_IS_CONSTANT_EVALUATED
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_is_constant_evaluated) || \
    (defined(__GNUC__) && !defined(__clang__) && __GNUC__ >= 9)
#define CANN_ASC_STL_DETAIL_BUILTIN_IS_CONSTANT_EVALUATED(...) __builtin_is_constant_evaluated(__VA_ARGS__)
#endif
#endif
#if defined(CANN_ASC_STL_DETAIL_BUILTIN_IS_CONSTANT_EVALUATED)
#define asc_stl_lib_is_constant_evaluated 201811L
#endif

// source_location::current must be immediate. The Device subset cannot provide
// the standard's string observers, even when the compiler supports consteval.
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && CANN_ASC_STL_DETAIL_HAS_CONSTEVAL() && \
    (CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_FILE) || defined(__GNUC__)) &&           \
    (CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_LINE) || defined(__GNUC__)) &&           \
    (CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_FUNCTION) || defined(__GNUC__))
#define asc_stl_lib_source_location 201907L
#define CANN_ASC_STL_DETAIL_SOURCE_LOCATION_CURRENT consteval
#else
#define CANN_ASC_STL_DETAIL_SOURCE_LOCATION_CURRENT constexpr
#endif

// These capabilities describe ASC-STL's selected interface subsets in the
// current supported configuration. They do not describe the Host std library
// or claim full conformance to an entire ISO library revision.
#define asc_stl_lib_has_source_location 1
#define asc_stl_lib_has_unreachable 1
#define asc_stl_lib_has_type_identity 1
#define asc_stl_lib_has_endian 1
#define asc_stl_lib_has_concept_predicates 1
#define asc_stl_lib_has_native_concepts CANN_ASC_STL_DETAIL_HAS_CONCEPTS()
#define asc_stl_lib_has_span 1
#define asc_stl_lib_has_to_array 1
#define asc_stl_lib_has_mdspan 1
#define asc_stl_lib_has_submdspan 1
#define asc_stl_lib_has_expected 1
#define asc_stl_lib_has_optional_reference 1
#define asc_stl_lib_has_inplace_vector 1
#define asc_stl_lib_has_philox 1
#define asc_stl_lib_has_allocate_at_least 1
#define asc_stl_lib_has_format_to_n_result 1
#define asc_stl_lib_has_format CANN_ASC_STL_DETAIL_HAS_CONSTEVAL()

#if defined(asc_stl_lib_is_constant_evaluated)
#define asc_stl_lib_has_is_constant_evaluated 1
#else
#define asc_stl_lib_has_is_constant_evaluated 0
#endif

// Existing implementation vocabulary; these are not public feature macros.
#define asc_stl_lib_detail_feature_bool_constant asc_stl_lib_bool_constant
#define asc_stl_lib_detail_feature_integral_constant_callable asc_stl_lib_integral_constant_callable
#define asc_stl_lib_detail_feature_void_t asc_stl_lib_void_t
#define asc_stl_lib_detail_feature_endian asc_stl_lib_endian
#define asc_stl_lib_detail_feature_type_identity asc_stl_lib_type_identity
#define asc_stl_lib_detail_feature_unreachable asc_stl_lib_unreachable
#if defined(asc_stl_lib_is_constant_evaluated)
#define asc_stl_lib_detail_feature_is_constant_evaluated asc_stl_lib_is_constant_evaluated
#endif

#endif  // asc_stl_lib_guard_std_detail_version_features_h
