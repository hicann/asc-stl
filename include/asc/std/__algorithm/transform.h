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

#ifndef asc_stl_lib_guard_std_detail_algorithm_transform_h
#define asc_stl_lib_guard_std_detail_algorithm_transform_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class _InputIterator, class _OutputIterator, class _UnaryOperation>
CANN_ASC_STL_API constexpr _OutputIterator transform(
    _InputIterator __first, _InputIterator __last, _OutputIterator __result, _UnaryOperation __unary_op)
{
    for (; __first != __last; ++__first, (void)++__result) {
        *__result = __unary_op(*__first);
    }
    return __result;  // NOLINT(build/include_what_you_use)
}

template <class _InputIterator1, class _InputIterator2, class _OutputIterator, class _BinaryOperation>
CANN_ASC_STL_API constexpr _OutputIterator transform(  // NOLINT(build/include_what_you_use)
    _InputIterator1 __first1, _InputIterator1 __last1, _InputIterator2 __first2, _OutputIterator __result,
    _BinaryOperation __binary_op)
{
    for (; __first1 != __last1; ++__first1, (void)++__first2, (void)++__result) {
        *__result = __binary_op(*__first1, *__first2);
    }
    return __result;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_transform_h
