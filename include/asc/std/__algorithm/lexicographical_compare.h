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

#ifndef asc_stl_lib_guard_std_detail_algorithm_lexicographical_compare_h
#define asc_stl_lib_guard_std_detail_algorithm_lexicographical_compare_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__algorithm/comp.h>
#include <asc/std/__algorithm/comp_ref_type.h>
#include <asc/std/__iterator/iterator_traits.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class InputIterator1, class InputIterator2, class Compare>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr bool lexicographical_compare(
    InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2, Compare compare)
{
    for (; first1 != last1 && first2 != last2; ++first1, (void)++first2) {
        if (compare(*first1, *first2)) {
            return true;
        }
        if (compare(*first2, *first1)) {
            return false;
        }
    }
    return first1 == last1 && first2 != last2;
}

template <class InputIterator1, class InputIterator2>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr bool lexicographical_compare(
    InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
{
    return ::asc::std::lexicographical_compare(first1, last1, first2, last2, __less{});
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_lexicographical_compare_h
