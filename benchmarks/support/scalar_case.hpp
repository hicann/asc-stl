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

#include "bench_host.hpp"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstdint>
#include <string_view>
#include <vector>

namespace scalar_bench {
template <bool Minimum, bool Highest = false, class Run>
int run_case(int argc, char** argv, Run run)
{
    if (argc != 3) return 2;
    const std::string_view variant(argv[1]), size_arg(argv[2]);
    const bool with_comp = Minimum && variant == "with_comp";
    if (variant != "base" && !with_comp) return 2;
    int n = 0;
    const auto parsed = std::from_chars(size_arg.data(), size_arg.data()+size_arg.size(), n);
    if (parsed.ec != std::errc{} || parsed.ptr != size_arg.data()+size_arg.size() || n < 1 || n > (1<<28)) return 2;
    std::vector<int> host(n);
    // Generate reproducible 32-bit inputs with 42 as the first value.
    std::uint32_t state = 42;
    for (int& value : host) {
        value = static_cast<int>(state);
        state = state * 1664525u + 1013904223u;
    }
    const int expected = Minimum ? static_cast<int>((Highest ? std::max_element(host.begin(),host.end()) : std::min_element(host.begin(),host.end()))-host.begin())
                                 : static_cast<int>(std::count(host.begin(),host.end(),42));
    bench::Session session;
    bench::Buffer<int> input(n);
    input.upload(host.data(), n);
    const int observed = run(session, input.get(), n, with_comp);
    if (observed != expected) {
        std::fprintf(stderr,"expected %d, observed %d\n",expected,observed);
        return 1;
    }
    std::printf("PASS %s %d\n", argv[1], n);
    return 0;
}
}  // namespace scalar_bench
