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

#include <asc/std/version>
#include <asc/std/source_location>
#include <asc/std/type_traits>
#include <asc/std/bit>
#include <asc/std/utility>

#include "support/std_feature_semantics.h"

static_assert(asc_stl_lib_has_concept_predicates && asc_stl_lib_has_span && asc_stl_lib_has_to_array);
static_assert(asc_stl_lib_has_mdspan && asc_stl_lib_has_submdspan && asc_stl_lib_has_expected);
static_assert(asc_stl_lib_has_optional_reference && asc_stl_lib_has_inplace_vector && asc_stl_lib_has_philox);
static_assert(asc_stl_lib_has_allocate_at_least && asc_stl_lib_has_format_to_n_result);
#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
static_assert(asc_stl_lib_has_native_concepts);
#else
static_assert(!asc_stl_lib_has_native_concepts);
#endif
#if defined(__cpp_consteval)
static_assert(asc_stl_lib_has_format);
#else
static_assert(!asc_stl_lib_has_format);
#endif

int main()
{
    static_assert(asc_stl_lib_has_source_location && asc_stl_lib_has_unreachable);
    static_assert(asc_stl_lib_has_type_identity && asc_stl_lib_has_endian);
    static_assert(asc_stl_lib_detail_feature_type_identity == 201806L);
    static_assert(asc_stl_lib_detail_feature_endian == 201907L);
    static_assert(asc_stl_lib_detail_feature_unreachable == 202202L);
    static_assert(asc::std::is_same_v<asc::std::type_identity_t<int>, int>);
    static_assert(asc::std::source_location::current().line() != 0);
    static_assert(asc::std::endian::little != asc::std::endian::big);
#if asc_stl_lib_has_is_constant_evaluated
    static_assert(asc::std::is_constant_evaluated());
#endif
    const auto unavailable = &asc::std::unreachable;
    (void)unavailable;
    static_assert(std_feature_tests::semantics());
    static_assert(std_feature_tests::numeric_semantics());
    return std_feature_tests::semantics() && std_feature_tests::numeric_semantics() &&
            std_feature_tests::storage_semantics() ?
        0 :
        1;
}
