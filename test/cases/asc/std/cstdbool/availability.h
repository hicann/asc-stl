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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstdbool_availability_h
#define asc_stl_lib_guard_test_cases_asc_std_cstdbool_availability_h

#include <asc/std/cstdbool>

#if __cplusplus < 202002L
static_assert(__bool_true_false_are_defined == 1);
#elif defined(__bool_true_false_are_defined)
#error "The C++17 compatibility macro was removed in C++20"
#endif

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstdbool_availability_h
