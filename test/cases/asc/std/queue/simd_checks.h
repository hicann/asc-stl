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

#ifndef asc_stl_lib_guard_test_cases_asc_std_queue_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_queue_simd_checks_h

#include <asc/std/functional>
#include <asc/std/queue>
#include <asc/std/type_traits>
#include "../../../../support/fixed_sequence.h"

namespace asc_stl_test_queue {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using sequence = asc_stl_test::fixed_sequence<int, 4>;
    using heap = s::priority_queue<int, sequence, s::greater<int>>;
    using fifo = s::queue<int, sequence>;
    static_assert(s::is_same_v<heap::const_reference, const int&>);
    static_assert(s::is_same_v<heap::container_type, sequence>);
    static_assert(s::is_same_v<heap::reference, int&>);
    static_assert(s::is_same_v<heap::size_type, typename sequence::size_type>);
    static_assert(s::is_same_v<heap::value_compare, s::greater<int>>);
    static_assert(s::is_same_v<heap::value_type, int>);
    static_assert(s::is_same_v<fifo::const_reference, const int&>);
    static_assert(s::is_same_v<fifo::container_type, sequence>);
    static_assert(s::is_same_v<fifo::reference, int&>);
    static_assert(s::is_same_v<fifo::size_type, typename sequence::size_type>);
    static_assert(s::is_same_v<fifo::value_type, int>);
    heap priority;
    fifo pending;
    if (!priority.empty() || pending.size() != 0)
        return 1;
    priority.push(seed);
    priority.push(-seed);
    pending.push(seed);
    pending.push(-seed);
    return priority.top() == -seed && pending.front() == seed && pending.back() == -seed ? 0 : 2;
}
}  // namespace asc_stl_test_queue

#endif  // asc_stl_lib_guard_test_cases_asc_std_queue_simd_checks_h
