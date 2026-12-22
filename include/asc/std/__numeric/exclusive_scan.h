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

#ifndef asc_stl_lib_guard_std_detail_numeric_exclusive_scan_h
#define asc_stl_lib_guard_std_detail_numeric_exclusive_scan_h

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
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class InputIterator, class OutputIterator, class T, class BinaryOperation>
CANN_ASC_STL_API constexpr OutputIterator exclusive_scan(
    InputIterator first, InputIterator last, OutputIterator result, T init, BinaryOperation binary_op)
{
    if (first != last) {
        T temporary(binary_op(init, *first));
        while (true) {
            *result = ::asc::std::move(init);
            ++result;
            ++first;
            if (first == last) {
                break;
            }
            init = ::asc::std::move(temporary);  // NOLINT(build/include_what_you_use)
            temporary = binary_op(init, *first);
        }
    }
    return result;
}

template <class InputIterator, class OutputIterator, class T>
CANN_ASC_STL_API constexpr OutputIterator exclusive_scan(
    InputIterator first, InputIterator last, OutputIterator result, T init)
{
    return ::asc::std::exclusive_scan(first, last, result, init, ::asc::std::plus<>());
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_exclusive_scan_h
