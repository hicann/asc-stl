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

void launch_copy_if(const int* in, int* out, unsigned* counts, unsigned n, unsigned span,
                    unsigned partitions, unsigned& returned, void* stream);

inline int run_copy_if_case(int argc, char** argv)
{
    const unsigned n = selection_elements(argc, argv);
    if (!n) return 2;
    bench::Session session;
    SelectionGrid grid(n);
    bench::Buffer<int> input(n), output(n);
    bench::Buffer<unsigned> counts(grid.partitions + 1);
    std::vector<int> host(n, -1);
    output.upload(host.data(), n);
    for (unsigned i = 0; i < n; ++i) host[i] = static_cast<int>(selection_bits(i) % 43);
    input.upload(host.data(), n);
    unsigned returned = n + 1;
    session.sync();
    session.measure([&] {
        launch_copy_if(input.get(), output.get(), counts.get(), n, grid.span, grid.partitions, returned, session.stream());
    });
    session.sync();
    std::vector<unsigned> offsets(grid.partitions + 1);
    counts.download(offsets.data(), offsets.size());
    returned = offsets.back();
    output.download(host.data(), n);
    unsigned selected = 0;
    for (unsigned i = 0; i < n; ++i) {
        int value = static_cast<int>(selection_bits(i) % 43);
        if ((value & 1) == 0) {
            if (host[selected] != value) {
                std::fprintf(stderr, "copy_if output mismatch at %u\n", selected);
                return 1;
            }
            ++selected;
        }
    }
    if (returned != selected || !std::all_of(host.begin() + selected, host.end(), [](int x) { return x == -1; })) {
        std::fprintf(stderr, "copy_if length or unwritten tail mismatch; expected %u, got %u\n", selected, returned);
        return 1;
    }
    std::printf("PASS base %u\n", n);
    return 0;
}
