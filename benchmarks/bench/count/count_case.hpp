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
#include "../../support/int_selection.hpp"
#include <vector>

void launch_count(const int* input, unsigned* partial, unsigned n, unsigned span, unsigned partitions,
                  unsigned& result, void* stream);

inline int run_count_case(int argc, char** argv)
{
    const unsigned n = selection_elements(argc, argv);
    if (!n) return 2;
    bench::Session session;
    SelectionGrid grid(n);
    bench::Buffer<int> in(n);
    bench::Buffer<unsigned> partial(grid.partitions + 1);
    std::vector<int> host(n);
    unsigned expected = 0;
    for (unsigned i = 0; i < n; ++i) {
        // Generate values across the signed integer range.
        host[i] = static_cast<int>(static_cast<long long>(selection_bits(i)) - 2147483648LL);
        expected += host[i] == 42;
    }
    in.upload(host.data(), n);
    unsigned returned = n + 1;
    session.sync();
    session.measure([&] { launch_count(in.get(), partial.get(), n, grid.span, grid.partitions, returned, session.stream()); });
    session.sync();
    std::vector<unsigned> parts(grid.partitions + 1);
    partial.download(parts.data(), parts.size());
    returned = parts.back();
    if (expected != returned) {
        std::fprintf(stderr, "expected count %u, got %u\n", expected, returned);
        return 1;
    }
    // The full-range random input rarely contains 42; exercise positive counts outside the measurement.
    host[0] = 42;
    in.upload(host.data(), 1);
    launch_count(in.get(), partial.get(), 1, 1, 1, returned, session.stream());
    session.sync();
    unsigned smoke[2]{};
    partial.download(smoke, 2);
    returned = smoke[1];
    if (returned != 1) return 1;
    std::printf("PASS base %u\n", n);
    return 0;
}
