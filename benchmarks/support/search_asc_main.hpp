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

// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "search_case.hpp"

void launch_search(const int*, int, bool, int*, void*);

namespace search_bench {
template <Operation Op>
int asc_main(int argc, char** argv)
{
    return main_case<Op>(argc, argv, [](bench::Session& session, const int* data, Input test) {
        bench::Buffer<int> result(1);
        const int initial = Op == Operation::any ? -1 : test.elements + 1;
        result.upload(&initial, 1);
        session.measure([&] { launch_search(data, test.elements, test.alternate, result.get(), session.stream()); });
        int observed;
        result.download(&observed, 1);
        return observed;
    });
}
}  // namespace search_bench
