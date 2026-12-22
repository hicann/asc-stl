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

#ifndef asc_stl_lib_guard_std_detail_algorithm_comp_ref_type_h
#define asc_stl_lib_guard_std_detail_algorithm_comp_ref_type_h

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
#include <asc/std/__utility/declval.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class _Compare>
struct __debug_less {
    _Compare& __comp_;
    CANN_ASC_STL_API constexpr __debug_less(_Compare& __c) : __comp_(__c)
    {}

    template <class _Tp, class _Up>
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr bool operator()(const _Tp& __x, const _Up& __y)
    {
        bool __r = __comp_(__x, __y);
        if (__r) {
            __do_compare_assert(0, __y, __x);
        }
        return __r;
    }

    template <class _Tp, class _Up>
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr bool operator()(_Tp& __x, _Up& __y)
    {
        bool __r = __comp_(__x, __y);
        if (__r) {
            __do_compare_assert(0, __y, __x);
        }
        return __r;
    }

    template <class _LHS, class _RHS>
    CANN_ASC_STL_API constexpr decltype((void)declval<_Compare&>()(declval<_LHS&>(), declval<_RHS&>()))
    __do_compare_assert(int, [[maybe_unused]] _LHS& __l, [[maybe_unused]] _RHS& __r)
    {
        CANN_ASC_STL_DETAIL_ASSERT(!__comp_(__l, __r), "Comparator does not induce a strict weak ordering");
    }

    template <class _LHS, class _RHS>
    CANN_ASC_STL_API constexpr void __do_compare_assert(long, _LHS&, _RHS&)
    {}
};

// Check the reverse comparison only when library checks are enabled.
#if CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED
template <class _Comp>
using __comp_ref_type = __debug_less<_Comp>;
#else
template <class _Comp>
using __comp_ref_type = _Comp&;
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_comp_ref_type_h
