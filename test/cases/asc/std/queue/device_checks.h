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

#ifndef asc_stl_lib_guard_test_cases_asc_std_queue_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_queue_device_checks_h

#include <asc/std/queue>
#include "../../../../support/fixed_sequence.h"

namespace asc_stl_test_queue {
struct heap_order {
    bool smallest_first;
    asc_stl_lib_api bool operator()(int a, int b) const
    {
        return smallest_first ? a > b : a < b;
    }
};

template <class SourceType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_fifo_order(int seed, SourceType& source, int duplicate)
{
    using sequence = asc_stl_test::fixed_sequence<int, 8>;
    asc::std::queue<int, sequence> fifo(static_cast<sequence&&>(source)), other;
    fifo.push(duplicate);
    fifo.push(seed + 1);
    int& newest = fifo.emplace(0);
    if (&newest != &fifo.back() || &fifo.front() == &fifo.back())
        return 4;
    newest = seed + 2;
    fifo.swap(other);
    const auto& read = other;
    const int in_order[] = {seed, -seed, -seed, seed + 1, seed + 2};
    for (int i = 0; i != 5; ++i) {
        if (read.front() != in_order[i] || read.back() != seed + 2 || read.size() != static_cast<unsigned>(5 - i))
            return 5;
        if (i == 4 && &read.front() != &read.back())
            return 6;
        other.pop();
    }
    return fifo.empty() && other.empty() && other.size() == 0 ? 0 : 7;
}

asc_stl_lib_api int repeated_values(int seed)
{
    using sequence = asc_stl_test::fixed_sequence<int, 8>;
    using heap_type = asc::std::priority_queue<int, sequence, heap_order>;
    sequence source;
    source.push_back(seed);
    source.push_back(-seed);
    heap_type low(heap_order{true}, source), high(heap_order{false});
    const int duplicate = -seed;
    low.push(duplicate);
    low.push(seed + 1);
    low.emplace(0);
    if (source.size() != 2 || low.size() != 5 || low.top() != -seed || !high.empty())
        return 1;
    low.swap(high);
    // high now holds the minimum-first comparator together with its heap.
    high.emplace(-seed - 1);
    const int expected[] = {-seed - 1, -seed, -seed, 0, seed, seed + 1};
    for (int i = 0; i != 6; ++i) {
        if (high.empty() || high.top() != expected[i] || high.size() != static_cast<unsigned>(6 - i))
            return 2;
        high.pop();
    }
    if (!high.empty() || high.size() != 0 || !low.empty())
        return 3;
    return check_fifo_order(seed, source, duplicate);
}

asc_stl_lib_api int check(int seed = 7)
{
    using sequence = asc_stl_test::fixed_sequence<int, 8>;
    if (int status = repeated_values(seed))
        return 10 + status;
    using adaptor = asc::std::queue<int, sequence>;
    sequence input;
    input.push_back(seed - 2);
    input.push_back(2);
    adaptor values(input);
    adaptor spare;
    values.swap(spare);
    if (!values.empty() || spare.size() != 2 || spare.front() != seed - 2)
        return 1;
    spare.pop();
    if (spare.front() != 2)
        return 2;

    asc::std::priority_queue<int, sequence> heap, reversed;
    if (!heap.empty() || heap.size() != 0)
        return 3;
    for (int i = -2; i <= 2; ++i)
        heap.emplace(i + seed);
    reversed.emplace(seed - 9);
    heap.swap(reversed);
    if (heap.size() != 1 || heap.top() != seed - 9 || reversed.empty() || reversed.size() != 5)
        return 4;
    for (int i = 2; i >= -2; --i) {
        if (reversed.top() != seed + i || reversed.size() != static_cast<unsigned>(i + 3))
            return 5;
        reversed.pop();
    }

    return reversed.empty() ? 0 : 6;
}
}  // namespace asc_stl_test_queue

#endif  // asc_stl_lib_guard_test_cases_asc_std_queue_device_checks_h
