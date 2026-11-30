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

#ifndef ASC_STL_TEST_QUEUE_DEVICE_CHECKS_H
#define ASC_STL_TEST_QUEUE_DEVICE_CHECKS_H

#include <asc/std/queue>
#include "../../../../support/fixed_sequence.h"

namespace asc_stl_test_queue {
CANN_ASC_STL_API int check(int seed = 7)
{
    using sequence = asc_stl_test::fixed_sequence<int, 8>;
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

#endif  // ASC_STL_TEST_QUEUE_DEVICE_CHECKS_H
