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
#include "int_selection.hpp"
#include <vector>

enum class UpdateOp { fill_n, for_each, for_each_n, generate, generate_n };
void launch_update(int* values, unsigned n, void* stream);

inline int run_update_case(int argc, char** argv, UpdateOp operation)
{
    const unsigned n = selection_elements(argc, argv);
    if (!n) return 2;
    const bool square = operation == UpdateOp::for_each || operation == UpdateOp::for_each_n;
    bench::Session session;
    bench::Buffer<int> buffer(n);
    std::vector<int> data(n, square ? 1 : -1);
    buffer.upload(data.data(), n);
    session.sync();
    session.measure([&] { launch_update(buffer.get(), n, session.stream()); });
    session.sync();
    buffer.download(data.data(), n);
    int expected = square ? 1 : 42;
    for (unsigned i = 0; i < n; ++i) {
        if (data[i] != expected) {
            std::fprintf(stderr, "update mismatch at %u: %d vs %d\n", i, data[i], expected);
            return 1;
        }
    }
    if (square) {
        // Squaring one cannot distinguish a missing write. Test a non-fixed point outside the measured range.
        int two = 2;
        buffer.upload(&two, 1);
        launch_update(buffer.get(), 1, session.stream());
        session.sync();
        buffer.download(&two, 1);
        if (two != 4) return 1;
    }
    std::printf("PASS base %u\n", n);
    return 0;
}
