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

#ifndef asc_stl_lib_guard_detail_parallel_partition_h
#define asc_stl_lib_guard_detail_parallel_partition_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__parallel/radix_sort.h>
#include <asc/std/__utility/move.h>

namespace asc::detail {
// Hoare-style two-end exchange: satisfies the std::partition contract of a
// two-block range without preserving relative order (unlike
// stable_partition_operation below, which keeps input order). The returned
// left-first distance is the length of the satisfied block.
template <class Forward, class Predicate>
struct partition_operation {
    Forward first;
    Forward last;
    __SIZE_TYPE__* output;
    Predicate predicate;
    CANN_ASC_STL_DEVICE_API void operator()()
    {
        Forward left = first;
        Forward right = last;
        while (true) {
            while (left != right && predicate(*left))
                ++left;
            if (left == right)
                break;
            do {
                --right;
            } while (left != right && !predicate(*right));
            if (left == right)
                break;
            auto value = static_cast<decltype(*left)&&>(*left);
            *left = static_cast<decltype(*right)&&>(*right);
            *right = static_cast<decltype(value)&&>(value);
            ++left;
        }
        *output = static_cast<__SIZE_TYPE__>(left - first);
    }
};
template <class Input, class Output1, class Output2, class Predicate>
struct partition_copy_operation {
    Input first;
    Input last;
    Output1 true_result;
    Output2 false_result;
    __SIZE_TYPE__* output;
    Predicate predicate;
    CANN_ASC_STL_DEVICE_API void operator()()
    {
        __SIZE_TYPE__ selected{};
        __SIZE_TYPE__ rejected{};
        for (; first != last; ++first) {
            if (predicate(*first)) {
                true_result[selected] = *first;
                ++selected;
            } else {
                false_result[rejected] = *first;
                ++rejected;
            }
        }
        // The frontend contract exposes a single selected-count sink: only the
        // true count is written; the rejected count is the input length minus
        // it, so callers never need to reserve a second slot.
        *output = selected;
    }
};
template <class Random, class Predicate>
struct stable_partition_operation {
    using element = range_element<Random>;

    Random first;
    Random last;
    __SIZE_TYPE__* output;
    Predicate predicate;
    element* buffer;
    CANN_ASC_STL_DEVICE_API void operator()()
    {
        Random write = first;
        if (buffer != nullptr) {
            // Compact the selected elements in place. Only rejected elements need scratch.
            element* rejected_end = buffer;
            for (Random current = first; current != last; ++current) {
                if (predicate(*current)) {
                    if (write != current)
                        *write = ::asc::std::move(*current);  // NOLINT(build/include_what_you_use)
                    ++write;
                } else {
                    *rejected_end = ::asc::std::move(*current);  // NOLINT(build/include_what_you_use)
                    ++rejected_end;
                }
            }
            *output = static_cast<__SIZE_TYPE__>(write - first);
            for (element* rejected = buffer; rejected != rejected_end; ++rejected, ++write)
                *write = ::asc::std::move(*rejected);  // NOLINT(build/include_what_you_use)
            return;
        }
        // Without scratch, rotate each selected element into its stable position.
        for (Random current = first; current != last; ++current) {
            if (!predicate(*current))
                continue;
            if (write != current) {
                auto value = ::asc::std::move(*current);  // NOLINT(build/include_what_you_use)
                for (Random position = current; position != write; --position)
                    *position = ::asc::std::move(*(position - 1));  // NOLINT(build/include_what_you_use)
                *write = ::asc::std::move(value);                   // NOLINT(build/include_what_you_use)
            }
            ++write;
        }
        *output = static_cast<__SIZE_TYPE__>(write - first);
    }
};
}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_parallel_partition_h
