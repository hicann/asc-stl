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

#ifndef asc_stl_lib_guard_std_detail_algorithm_move_backward_h
#define asc_stl_lib_guard_std_detail_algorithm_move_backward_h

#include <asc/__detail/assert.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__algorithm/copy.h>
#include <asc/std/__algorithm/unwrap_iter.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/is_trivially_copyable.h>
#include <asc/std/__type_traits/remove_const.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/pair.h>
#include <asc/std/cstddef>

CANN_ASC_STL_BEGIN_NAMESPACE

// General element-wise backward move returning (source first, result end). The
// first template parameter is a policy placeholder (defaults to void) so
// policy-dispatched internal algorithms can reuse this template as
// __move_backward<policy>(...).
template <class _AlgPolicy = void, class _BidirectionalIterator, class _OutputIterator>
CANN_ASC_STL_API constexpr pair<_BidirectionalIterator, _OutputIterator> __move_backward(
    _BidirectionalIterator __first, _BidirectionalIterator __last, _OutputIterator __result)
{
    while (__first != __last) {
        *--__result = ::asc::std::move(*--__last);  // NOLINT(build/include_what_you_use)
    }
    return {__first, __result};
}

// Trivially copyable pointer specialization: backward moving degenerates to a
// memmove bit transfer (the destination range shifts as a whole); constant
// evaluation and device TUs fall back to the element-wise backward move loop,
// semantically equivalent.
template <class _AlgPolicy = void, class _Tp, class _Up, enable_if_t<is_same_v<remove_const_t<_Tp>, _Up>, int> = 0,
    enable_if_t<is_trivially_copyable_v<_Up>, int> = 0>
CANN_ASC_STL_API constexpr pair<_Tp*, _Up*> __move_backward(_Tp* __first, _Tp* __last, _Up* __result)
{
    const ptrdiff_t __n = __last - __first;
    CANN_ASC_STL_DETAIL_ASSERT(__n >= 0, "move_backward: invalid range");
    if (__n > 0) {
        if (::asc::std::__memmove_dispatch(__result - __n, __first, static_cast<size_t>(__n))) {
            return {__last, __result - __n};
        }
        for (ptrdiff_t __i = 1; __i <= __n; ++__i) {
            *(__result - __i) = ::asc::std::move(*(__last - __i));  // NOLINT(build/include_what_you_use)
        }
    }
    return {__last, __result - __n};
}

template <class BidirectionalIterator1, class BidirectionalIterator2>
CANN_ASC_STL_API constexpr BidirectionalIterator2 move_backward(
    BidirectionalIterator1 first, BidirectionalIterator1 last, BidirectionalIterator2 result)
{
    return ::asc::std::__move_backward(::asc::std::__unwrap_iter(first), ::asc::std::__unwrap_iter(last), result)
        .second;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_move_backward_h
