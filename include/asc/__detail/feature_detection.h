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

#ifndef asc_stl_lib_guard_detail_feature_detection_h
#define asc_stl_lib_guard_detail_feature_detection_h

#if defined(_MSVC_LANG)
#define asc_stl_lib_detail_cplusplus _MSVC_LANG
#else
#define asc_stl_lib_detail_cplusplus __cplusplus
#endif

#define asc_stl_lib_detail_has_cxx17() (asc_stl_lib_detail_cplusplus >= 201703L)
#define asc_stl_lib_detail_has_cxx20() (asc_stl_lib_detail_cplusplus >= 202002L)
#define asc_stl_lib_detail_has_cxx23() (asc_stl_lib_detail_cplusplus >= 202302L)

// Numeric standard-version ladder, mirroring the __cplusplus checkpoints
// (199711L -> 2003, 201103L -> 2011, ..., 202302L -> 2023, newer -> 2024).
// Guarded so a surrounding build that already established a value for it is
// never redefined; numeric comparisons against asc_stl_lib_detail_std_ver
// are the preferred spelling for dialect ladders, keeping the boolean
// HAS_CXX*() gates for feature code.
#ifndef asc_stl_lib_detail_std_ver
#if asc_stl_lib_detail_cplusplus <= 199711L
#define asc_stl_lib_detail_std_ver 2003
#elif asc_stl_lib_detail_cplusplus <= 201103L
#define asc_stl_lib_detail_std_ver 2011
#elif asc_stl_lib_detail_cplusplus <= 201402L
#define asc_stl_lib_detail_std_ver 2014
#elif asc_stl_lib_detail_cplusplus <= 201703L
#define asc_stl_lib_detail_std_ver 2017
#elif asc_stl_lib_detail_cplusplus <= 202002L
#define asc_stl_lib_detail_std_ver 2020
#elif asc_stl_lib_detail_cplusplus <= 202302L
#define asc_stl_lib_detail_std_ver 2023
#else
#define asc_stl_lib_detail_std_ver 2024
#endif
#endif  // asc_stl_lib_detail_std_ver

#if asc_stl_lib_detail_has_cxx20() && defined(__cpp_concepts) && __cpp_concepts >= 201907L
#define asc_stl_lib_detail_has_concepts() 1
#else
#define asc_stl_lib_detail_has_concepts() 0
#endif

#if asc_stl_lib_detail_has_cxx20() && defined(__cpp_char8_t) && __cpp_char8_t >= 201811L
#define asc_stl_lib_detail_has_char8_t() 1
#else
#define asc_stl_lib_detail_has_char8_t() 0
#endif

#if asc_stl_lib_detail_has_cxx20() && defined(__cpp_impl_three_way_comparison) && \
    __cpp_impl_three_way_comparison >= 201907L
#define asc_stl_lib_detail_has_three_way_comparison() 1
#else
#define asc_stl_lib_detail_has_three_way_comparison() 0
#endif

#if asc_stl_lib_detail_has_cxx20() && defined(__cpp_consteval) && __cpp_consteval >= 201811L
#define asc_stl_lib_detail_has_consteval() 1
#elif asc_stl_lib_detail_has_cxx20() && defined(__BISHENG_CCEC__) && defined(__is_identifier)
// BiSheng CCE 15 enforces immediate-function semantics but omits the standard
// feature macro. Its keyword probe covers that verified compiler path without
// enabling consteval for ordinary Clang or inventing a standard feature macro.
#if !__is_identifier(consteval)
#define asc_stl_lib_detail_has_consteval() 1
#else
#define asc_stl_lib_detail_has_consteval() 0
#endif
#else
#define asc_stl_lib_detail_has_consteval() 0
#endif

#if asc_stl_lib_detail_cplusplus > 202002L && defined(__cpp_multidimensional_subscript) && \
    __cpp_multidimensional_subscript >= 202110L
#define asc_stl_lib_detail_has_multidimensional_subscript() 1
#else
#define asc_stl_lib_detail_has_multidimensional_subscript() 0
#endif

#endif  // asc_stl_lib_guard_detail_feature_detection_h
