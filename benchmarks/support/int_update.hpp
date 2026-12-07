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
