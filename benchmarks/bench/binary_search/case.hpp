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

#include "../../support/bench_host.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

namespace lookup_bench {
constexpr int table_size = 65536;

template <class Launch>
int run_case(int argc, char** argv, Launch launch)
{
    if (argc != 3)
        return 2;
    const std::string_view size(argv[2]);
    const std::string_view variant(argv[1]);
    int queries = 0;
    const auto parsed = std::from_chars(size.data(), size.data() + size.size(), queries);
    if (parsed.ec != std::errc{} || parsed.ptr != size.data() + size.size() || queries < 1 || queries > (1 << 28) ||
        (variant != "lower-bound" && variant != "contains"))
        return 2;
    const bool contains = variant == "contains";
    // Each even key occurs twice; all odd keys are misses.
    std::vector<int> table(table_size);
    for (int i = 0; i < table_size; ++i)
        table[i] = i & ~1;
    auto key_at = [](int i) {
        const std::uint32_t hash = std::uint32_t(i) * 2654435761u;
        return static_cast<int>((hash ^ (hash >> 16)) % (table_size + 3)) - 1;
    };
    // Compute an independent answer for every possible key, including out-of-range queries.
    std::vector<int> answers(table_size + 3);
    for (int key = -1; key <= table_size + 1; ++key)
        answers[key + 1] = contains ?
            int(std::binary_search(table.begin(), table.end(), key)) :
            static_cast<int>(std::lower_bound(table.begin(), table.end(), key) - table.begin());
    std::vector<int> host(queries);
    for (int i = 0; i < queries; ++i)
        host[i] = key_at(i);
    bench::Session session;
    bench::Buffer<int> sorted(table_size);
    bench::Buffer<int> keys(queries);
    bench::Buffer<int> output(queries);
    sorted.upload(table.data(), table_size);
    keys.upload(host.data(), queries);
    std::fill(host.begin(), host.end(), -1);
    output.upload(host.data(), queries);
    session.measure(
        [&] { launch(sorted.get(), table_size, keys.get(), output.get(), queries, contains, session.stream()); });
    output.download(host.data(), queries);
    for (int i = 0; i < queries; ++i)
        if (host[i] != answers[key_at(i) + 1]) {
            std::fprintf(stderr, "query %d: expected %d, observed %d\n", i, answers[key_at(i) + 1], host[i]);
            return 1;
        }
    std::printf("PASS %s %d\n", argv[1], queries);
    return 0;
}
}  // namespace lookup_bench
