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

#ifndef asc_stl_lib_guard_std_detail_algorithm_nth_element_h
#define asc_stl_lib_guard_std_detail_algorithm_nth_element_h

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
#include <asc/std/__algorithm/comp.h>
#include <asc/std/__algorithm/comp_ref_type.h>
#include <asc/std/__algorithm/iter_swap.h>
#include <asc/std/__algorithm/iterator_operations.h>
#include <asc/std/__algorithm/min_element.h>
#include <asc/std/__algorithm/sort.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__utility/move.h>

asc_stl_lib_begin_namespace

namespace __nth_element_detail {

//  stable, 2-3 compares, 0-2 swaps; returns the number of swaps performed.
//  Inlined here because this tree's sort internals do not expose __sort3.
template <class _Compare, class _ForwardIterator>
asc_stl_lib_api constexpr unsigned __sort3(
    _ForwardIterator __x, _ForwardIterator __y, _ForwardIterator __z, _Compare __c)
{
    unsigned __r = 0;
    if (!__c(*__y, *__x)) {      // if x <= y
        if (!__c(*__z, *__y)) {  // if y <= z
            return __r;          // x <= y && y <= z
        }
        // x <= y && y > z
        ::asc::std::iter_swap(__y, __z);  // x <= z && y < z
        __r = 1;
        if (__c(*__y, *__x)) {                // if x > y
            ::asc::std::iter_swap(__x, __y);  // x < y && y <= z
            __r = 2;
        }
        return __r;  // x <= y && y < z
    }
    if (__c(*__z, *__y)) {                // x > y, if y > z
        ::asc::std::iter_swap(__x, __z);  // x < y && y < z
        return 1;
    }
    ::asc::std::iter_swap(__x, __y);      // x > y && y <= z
    __r = 1;                              // x < y && x <= z
    if (__c(*__z, *__y)) {                // if y > z
        ::asc::std::iter_swap(__y, __z);  // x <= y && y < z
        __r = 2;
    }
    return __r;
}  // x <= y && y <= z

//  assumes size > 0
template <class _Compare, class _BidirectionalIterator>
asc_stl_lib_api constexpr void __selection_sort(
    _BidirectionalIterator __first, _BidirectionalIterator __last, _Compare __comp)
{
    _BidirectionalIterator __lm1 = __last;
    for (--__lm1; __first != __lm1; ++__first) {
        _BidirectionalIterator __i =
            ::asc::std::min_element(__first, __last, __comp);  // NOLINT(build/include_what_you_use)
        if (__i != __first) {
            ::asc::std::iter_swap(__first, __i);
        }
    }
}

template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr void __sort_small(_RandomAccessIterator& __first, _RandomAccessIterator& __last,
    _Compare& __comp, typename iterator_traits<_RandomAccessIterator>::difference_type __len)
{
    switch (__len) {
        case 0:
        case 1:
            return;
        case 2:
            if (__comp(*--__last, *__first)) {
                ::asc::std::iter_swap(__first, __last);
            }
            return;
        case 3: {
            _RandomAccessIterator __m = __first;
            __nth_element_detail::__sort3<_Compare>(__first, ++__m, --__last, __comp);
            return;
        }
    }
    __nth_element_detail::__selection_sort<_Compare>(__first, __last, __comp);
}

// Return true if no greater partition remains. Otherwise __i starts that partition.
template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr bool __partition_equal_prefix(_RandomAccessIterator& __first, _RandomAccessIterator& __last,
    _RandomAccessIterator& __i, _RandomAccessIterator& __j, _Compare& __comp)
{
    //  *__first == *__m, *__m <= all other elements
    //  Partition instead into [__first, __i) == *__first and *__first < [__i, __last)
    ++__i;  // __first + 1
    __j = __last;
    if (!__comp(*__first, *--__j)) {  // we need a guard if *__first == *(__last-1)
        while (true) {
            if (__i == __j) {
                return true;  // [__first, __last) all equivalent elements
            }
            if (__comp(*__first, *__i)) {
                ::asc::std::iter_swap(__i, __j);
                ++__i;
                break;
            }
            ++__i;
        }
    }
    //  [__first, __i) == *__first and *__first < [__j, __last) and __j == __last - 1
    if (__i == __j) {
        return true;
    }
    while (true) {
        while (!__comp(*__first, *__i)) {
            ++__i;
            asc_stl_lib_detail_assert(__i != __last,
                "Would read out of bounds, does your comparator satisfy the strict-weak ordering "
                "requirement?");
        }
        do {
            asc_stl_lib_detail_assert(__j != __first,
                "Would read out of bounds, does your comparator satisfy the strict-weak ordering "
                "requirement?");
            --__j;
        } while (__comp(*__first, *__j));
        if (__i >= __j) {
            break;
        }
        ::asc::std::iter_swap(__i, __j);
        ++__i;
    }
    //  [__first, __i) == *__first and *__first < [__i, __last)
    return false;
}

template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr unsigned __partition_around_pivot(_RandomAccessIterator& __first,
    _RandomAccessIterator& __last, _RandomAccessIterator& __i, _RandomAccessIterator& __j, _RandomAccessIterator& __m,
    _Compare& __comp)
{
    // The bounds are only used by checked builds.
    (void)__first;
    (void)__last;
    unsigned __n_swaps = 0;
    ++__i;
    //  j points beyond range to be tested, *__lm1 is known to be <= *__m
    //  if not yet partitioned...
    if (__i < __j) {
        //  known that *(__i - 1) < *__m
        while (true) {
            //  __m still guards upward moving __i
            while (__comp(*__i, *__m)) {
                ++__i;
                asc_stl_lib_detail_assert(__i != __last,
                    "Would read out of bounds, does your comparator satisfy the strict-weak "
                    "ordering requirement?");
            }
            //  It is now known that a guard exists for downward moving __j
            do {
                asc_stl_lib_detail_assert(__j != __first,
                    "Would read out of bounds, does your comparator satisfy the strict-weak "
                    "ordering requirement?");
                --__j;
            } while (!__comp(*__j, *__m));
            if (__i >= __j) {
                break;
            }
            ::asc::std::iter_swap(__i, __j);
            ++__n_swaps;
            //  It is known that __m != __j
            //  If __m just moved, follow it
            if (__m == __i) {
                __m = __j;
            }
            ++__i;
        }
    }
    //  [__first, __i) < *__m and *__m <= [__i, __last)
    if (__i != __m && __comp(*__m, *__i)) {
        ::asc::std::iter_swap(__i, __m);
        ++__n_swaps;
    }
    return __n_swaps;
}

template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr bool __partition_is_sorted(
    _RandomAccessIterator __first, _RandomAccessIterator& __last, _Compare& __comp)
{
    _RandomAccessIterator __previous = __first;
    while (++__first != __last) {
        if (__comp(*__first, *__previous)) {
            return false;
        }
        __previous = __first;
    }
    return true;
}

}  // namespace __nth_element_detail

template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr bool __nth_element_find_guard(
    _RandomAccessIterator& __i, _RandomAccessIterator& __j, _RandomAccessIterator __m, _Compare __comp)
{
    //  manually guard downward moving __j against __i
    while (true) {
        if (__i == --__j) {
            return false;
        }
        if (__comp(*__j, *__m)) {
            return true;  // found guard for downward moving __j, now use unguarded partition
        }
    }
}

template <class _Compare, class _RandomAccessIterator>
asc_stl_lib_api constexpr void __nth_element(
    _RandomAccessIterator __first, _RandomAccessIterator __nth, _RandomAccessIterator __last, _Compare __comp)
{
    //  _Compare is known to be a reference type
    using difference_type = typename iterator_traits<_RandomAccessIterator>::difference_type;
    const difference_type __limit = 7;
    while (true) {
        if (__nth == __last) {
            return;
        }
        difference_type __len = __last - __first;
        if (__len <= __limit) {
            __nth_element_detail::__sort_small<_Compare>(__first, __last, __comp, __len);
            return;
        }
        //  __len > __limit >= 3
        _RandomAccessIterator __m = __first + __len / 2;
        _RandomAccessIterator __lm1 = __last;
        unsigned __n_swaps = __nth_element_detail::__sort3<_Compare>(__first, __m, --__lm1, __comp);
        //  *__m is median
        //  partition [__first, __m) < *__m and *__m <= [__m, __last)
        //  (this inhibits tossing elements equivalent to __m around unnecessarily)
        _RandomAccessIterator __i = __first;
        _RandomAccessIterator __j = __lm1;
        //  j points beyond range to be tested, *__lm1 is known to be <= *__m
        //  The search going up is known to be guarded but the search coming down isn't.
        //  Prime the downward search with a guard.
        if (!__comp(*__i, *__m)) {  // if *__first == *__m
            //  *__first == *__m, *__first doesn't go in first part
            if (::asc::std::__nth_element_find_guard<_Compare>(__i, __j, __m, __comp)) {
                ::asc::std::iter_swap(__i, __j);
                ++__n_swaps;
            } else {
                if (__nth_element_detail::__partition_equal_prefix<_Compare>(__first, __last, __i, __j, __comp) ||
                    __nth < __i) {
                    return;
                }
                //  __nth_element the second part
                __first = __i;
                continue;
            }
        }
        __n_swaps += __nth_element_detail::__partition_around_pivot<_Compare>(__first, __last, __i, __j, __m, __comp);
        //  [__first, __i) < *__i and *__i <= [__i+1, __last)
        if (__nth == __i) {
            return;
        }
        // If no swaps were needed, check only the partition containing __nth.
        if (__n_swaps == 0) {
            const bool __sorted = __nth < __i ?
                __nth_element_detail::__partition_is_sorted<_Compare>(__first, __i, __comp) :
                __nth_element_detail::__partition_is_sorted<_Compare>(__i, __last, __comp);
            if (__sorted) {
                return;
            }
        }
        //  __nth_element on range containing __nth
        if (__nth < __i) {
            __last = __i;
        } else {
            __first = ++__i;
        }
    }
}

template <class _RandomAccessIterator, class _Compare>
asc_stl_lib_api constexpr void __nth_element_impl(
    _RandomAccessIterator __first, _RandomAccessIterator __nth, _RandomAccessIterator __last, _Compare& __comp)
{
    asc_stl_lib_detail_assert(__nth - __first >= 0 && __last - __nth >= 0, "nth_element: invalid range");
    if (__nth == __last) {
        return;
    }
    ::asc::std::__nth_element<__comp_ref_type<_Compare>>(__first, __nth, __last, __comp);
}

template <class RandomAccessIterator, class Compare>
asc_stl_lib_api constexpr void nth_element(
    RandomAccessIterator first, RandomAccessIterator nth, RandomAccessIterator last, Compare compare)
{
    ::asc::std::__nth_element_impl(::asc::std::move(first), ::asc::std::move(nth), ::asc::std::move(last), compare);
}

template <class RandomAccessIterator>
asc_stl_lib_api constexpr void nth_element(
    RandomAccessIterator first, RandomAccessIterator nth, RandomAccessIterator last)
{
    ::asc::std::nth_element(::asc::std::move(first), ::asc::std::move(nth),  // NOLINT(build/include_what_you_use)
        ::asc::std::move(last), __less{});                                   // NOLINT(build/include_what_you_use)
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_algorithm_nth_element_h
