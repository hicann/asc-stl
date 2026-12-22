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

#ifndef asc_stl_lib_guard_detail_parallel_scan_h
#define asc_stl_lib_guard_detail_parallel_scan_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

namespace asc::detail {
// Sequential-semantics baseline and a contract note: the inclusive branch
// folds the init into the first output (out[0] = binary(init, in[0])), which
// is this library's registered scan signature and differs from C++17
// std::inclusive_scan, whose overloads carry no init value. Parallelization
// path (later runtime work, kept as an anchor): iterative Hillis-Steele or
// Blelloch up-sweep/down-sweep over a ping-pong buffer carved from the policy
// temporary storage, with per-block exclusive offsets chained between tiles;
// both forms are non-recursive loops and therefore AI Core legal.
template <class Input, class Output, class T, class BinaryOperation, class UnaryOperation>
struct scan_operation {
    Input first;
    Input last;
    Output result;
    T init;
    BinaryOperation binary;
    UnaryOperation unary;
    bool inclusive;
    CANN_ASC_STL_DEVICE_API void operator()()
    {
        T value = init;
        for (; first != last; ++first, ++result) {
            if (inclusive) {
                value = binary(value, unary(*first));
                *result = value;
            } else {
                // Consume the input before writing the prefix when result aliases first.
                T previous = value;
                value = binary(value, unary(*first));
                *result = previous;
            }
        }
    }
};
// Identity unary operation consumed by the scan frontends in
// asc/__algorithm/frontend.h (the non-transform scan flavors pass it as the
// unary stage); also pinned directly by the runtime semantics suite.
template <class T>
struct identity_operation {
    CANN_ASC_STL_DEVICE_API T operator()(const T& value) const
    {
        return value;
    }
};
}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_parallel_scan_h
