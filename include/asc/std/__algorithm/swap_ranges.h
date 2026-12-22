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

#ifndef asc_stl_lib_guard_std_detail_algorithm_swap_ranges_h
#define asc_stl_lib_guard_std_detail_algorithm_swap_ranges_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__algorithm/iter_swap.h>
#include <asc/std/__algorithm/iterator_operations.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/pair.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// 2+2 iterators: truncate at the shorter of the two ranges, return both stop
// positions. The first template parameter is a policy placeholder (defaults to
// void) so policy-dispatched internal algorithms can reuse this template as
// __swap_ranges<policy>(...).
template <class _AlgPolicy = void, class _ForwardIterator1, class _Sentinel1, class _ForwardIterator2, class _Sentinel2>
CANN_ASC_STL_API constexpr pair<_ForwardIterator1, _ForwardIterator2> __swap_ranges(
    _ForwardIterator1 __first1, _Sentinel1 __last1, _ForwardIterator2 __first2, _Sentinel2 __last2)
{
    while (__first1 != __last1 && __first2 != __last2) {
        ::asc::std::iter_swap(__first1, __first2);
        ++__first1;
        ++__first2;
    }
    return {::asc::std::move(__first1), ::asc::std::move(__first2)};  // NOLINT(build/include_what_you_use)
}

// 2+1 iterators: requires the second range to be no shorter than the first.
template <class _AlgPolicy = void, class _ForwardIterator1, class _Sentinel1, class _ForwardIterator2>
CANN_ASC_STL_API constexpr pair<_ForwardIterator1, _ForwardIterator2> __swap_ranges(
    _ForwardIterator1 __first1, _Sentinel1 __last1, _ForwardIterator2 __first2)
{
    while (__first1 != __last1) {
        ::asc::std::iter_swap(__first1, __first2);
        ++__first1;
        ++__first2;
    }
    return {::asc::std::move(__first1), ::asc::std::move(__first2)};  // NOLINT(build/include_what_you_use)
}

template <class ForwardIterator1, class ForwardIterator2>
CANN_ASC_STL_API constexpr ForwardIterator2 swap_ranges(
    ForwardIterator1 first1, ForwardIterator1 last1, ForwardIterator2 first2)
{
    return ::asc::std::__swap_ranges(::asc::std::move(first1),
        ::asc::std::move(last1),   // NOLINT(build/include_what_you_use)
        ::asc::std::move(first2))  // NOLINT(build/include_what_you_use)
        .second;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_swap_ranges_h
