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

#ifndef asc_stl_lib_guard_std_detail_iterator_projected_h
#define asc_stl_lib_guard_std_detail_iterator_projected_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__iterator/concepts.h>
#include <asc/std/__iterator/incrementable_traits.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/remove_cvref.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class It, class Proj, class = void>
struct projected;

template <class It, class Proj>
struct projected<It, Proj, void_t<indirect_result_t<Proj&, It>>> {
    using value_type = remove_cvref_t<indirect_result_t<Proj&, It>>;
    // This declaration participates in Device unevaluated expressions too.
    // Pure SIMT still requires the execution-space annotation during lookup.
    CANN_ASC_STL_API indirect_result_t<Proj&, It> operator*() const;
};

template <class It, class Proj>
struct incrementable_traits<projected<It, Proj>> {
    using difference_type = iter_difference_t<It>;
};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_iterator_projected_h
