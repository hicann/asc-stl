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

#ifndef asc_stl_lib_guard_std_detail_numeric_inclusive_scan_h
#define asc_stl_lib_guard_std_detail_numeric_inclusive_scan_h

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
#include <asc/std/__type_traits/is_valid_expansion.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace __detail {

// Test implicit conversion of the result without materializing a proxy returned by *first.
template <class T>
void __scan_accept_result(T);

template <class T, class InputIterator, class BinaryOperation>
using __scan_with_lvalue = decltype(__detail::__scan_accept_result<T>(
    ::asc::std::declval<BinaryOperation&>()(::asc::std::declval<T&>(), *::asc::std::declval<InputIterator&>())));

template <class T, class InputIterator, class BinaryOperation>
CANN_ASC_STL_API constexpr void __inclusive_scan_step(T& acc, InputIterator& first, BinaryOperation& binary_op)
{
    if constexpr (_IsValidExpansion<__scan_with_lvalue, T, InputIterator, BinaryOperation>::value) {
        acc = binary_op(acc, *first);
    } else {
        // Preserve calls that require an rvalue accumulator.
        acc = binary_op(::asc::std::move(acc), *first);  // NOLINT(build/include_what_you_use)
    }
}

}  // namespace __detail

template <class InputIterator, class OutputIterator, class BinaryOperation>
CANN_ASC_STL_API constexpr OutputIterator inclusive_scan(
    InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op)
{
    if (first == last) {
        return result;
    }
    using Value = typename iterator_traits<InputIterator>::value_type;
    Value partial = *first;
    *result = partial;
    for (++first, ++result; first != last; ++first, ++result) {
        __detail::__inclusive_scan_step(partial, first, binary_op);
        *result = partial;
    }
    return result;
}

template <class InputIterator, class OutputIterator>
CANN_ASC_STL_API constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result)
{
    return ::asc::std::inclusive_scan(first, last, result, ::asc::std::plus<>());
}

template <class InputIterator, class OutputIterator, class T, class BinaryOperation>
CANN_ASC_STL_API constexpr OutputIterator inclusive_scan(
    InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op, T init)
{
    for (; first != last; ++first, ++result) {
        __detail::__inclusive_scan_step(init, first, binary_op);
        *result = init;
    }
    return result;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_inclusive_scan_h
