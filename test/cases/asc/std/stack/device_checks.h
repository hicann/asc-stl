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

#ifndef asc_stl_lib_guard_test_cases_asc_std_stack_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_stack_device_checks_h

#include <asc/std/stack>
#include "../../../../support/fixed_sequence.h"

namespace asc_stl_test_stack {
CANN_ASC_STL_API int check(int seed = 7)
{
    using sequence = asc_stl_test::fixed_sequence<int, 8>;
    using adaptor = asc::std::stack<int, sequence>;
    sequence input;
    input.push_back(seed - 2);
    input.push_back(2);
    adaptor values(input);
    adaptor spare;
    values.swap(spare);
    if (!values.empty() || spare.size() != 2 || spare.top() != 2)
        return 1;
    spare.pop();
    if (spare.top() != seed - 2)
        return 2;

    const int lvalue = seed + 3;
    spare.push(lvalue);
    spare.emplace(seed - 4);
    spare.push(seed + 5);
    const int order[] = {seed + 5, seed - 4, seed + 3, seed - 2};
    for (int expected : order) {
        if (spare.empty() || spare.top() != expected)
            return 3;
        spare.pop();
    }
    if (!spare.empty() || spare.size() != 0)
        return 4;
    sequence one;
    one.push_back(0);
    adaptor moved(static_cast<sequence&&>(one));
    int& added = moved.emplace();
    const adaptor& read = moved;
    if (&added != &read.top() || read.top() != 0)
        return 5;
    added = -seed;
    if (read.top() != -seed)
        return 6;
    moved.pop();
    return moved.size() == 1 && read.top() == 0 ? 0 : 7;
}
}  // namespace asc_stl_test_stack

#endif  // asc_stl_lib_guard_test_cases_asc_std_stack_device_checks_h
