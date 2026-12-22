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

#ifndef asc_stl_lib_guard_std_detail_numeric_adjacent_difference_h
#define asc_stl_lib_guard_std_detail_numeric_adjacent_difference_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class InputIterator, class OutputIterator>
CANN_ASC_STL_API constexpr OutputIterator adjacent_difference(
    InputIterator first, InputIterator last, OutputIterator result)
{
    if (first == last) {
        return result;
    }
    typename iterator_traits<InputIterator>::value_type previous = *first;
    *result = previous;
    for (++first, ++result; first != last; ++first, ++result) {
        typename iterator_traits<InputIterator>::value_type current = *first;
        *result = current - ::asc::std::move(previous);  // NOLINT(build/include_what_you_use)
        previous = ::asc::std::move(current);            // NOLINT(build/include_what_you_use)
    }
    return result;
}

template <class InputIterator, class OutputIterator, class BinaryOperation>
CANN_ASC_STL_API constexpr OutputIterator adjacent_difference(
    InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op)
{
    if (first == last) {
        return result;
    }
    typename iterator_traits<InputIterator>::value_type previous = *first;
    *result = previous;
    for (++first, ++result; first != last; ++first, ++result) {
        typename iterator_traits<InputIterator>::value_type current = *first;
        *result = binary_op(current, ::asc::std::move(previous));
        previous = ::asc::std::move(current);  // NOLINT(build/include_what_you_use)
    }
    return result;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_adjacent_difference_h
