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
#include <cstdint>

struct BenchFibonacci {
    template <class T>
    CANN_ASC_STL_API std::uint32_t operator()(T n) const
    {
        // Indexing: 0 and 1 map to zero, 2 maps to one.
        if (n <= 1)
            return 0;
        std::uint32_t older = 0, newer = 1;
        for (T i = 3; i <= n; ++i) {
            std::uint32_t next = older + newer;
            older = newer;
            newer = next;
        }
        return newer;
    }
};
