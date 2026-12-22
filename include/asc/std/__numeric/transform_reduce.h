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

#ifndef asc_stl_lib_guard_std_detail_numeric_transform_reduce_h
#define asc_stl_lib_guard_std_detail_numeric_transform_reduce_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__functional/operations.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class InputIterator1, class InputIterator2, class T>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr T transform_reduce(
    InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T init)
{
    for (; first1 != last1; ++first1, ++first2) {
        init = ::asc::std::move(init) + (*first1 * *first2);
    }
    return init;
}

template <class InputIterator1, class InputIterator2, class T, class BinaryOperation1, class BinaryOperation2>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr T transform_reduce(InputIterator1 first1, InputIterator1 last1,
    InputIterator2 first2, T init, BinaryOperation1 reduce_op, BinaryOperation2 transform_op)
{
    for (; first1 != last1; ++first1, ++first2) {
        init = reduce_op(::asc::std::move(init), transform_op(*first1, *first2));
    }
    return init;
}

template <class InputIterator, class T, class BinaryOperation, class UnaryOperation>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr T transform_reduce(
    InputIterator first, InputIterator last, T init, BinaryOperation reduce_op, UnaryOperation transform_op)
{
    for (; first != last; ++first) {
        init = reduce_op(::asc::std::move(init), transform_op(*first));  // NOLINT(build/include_what_you_use)
    }
    return init;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_transform_reduce_h
