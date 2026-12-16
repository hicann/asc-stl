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
#include <cstdio>
#include <string_view>
#include <vector>

#include "babelstream_op.hpp"
void launch_babelstream(StreamOp op, float* a, float* b, float* c, unsigned n, void* stream);

inline int measure_babelstream(StreamOp op, unsigned n, const char* variant)
{
    bench::Session session;
    bench::Buffer<float> a(op == StreamOp::mul ? 1 : n);
    bench::Buffer<float> b(n);
    bench::Buffer<float> c(n);
    std::vector<float> data(n);
    auto initialize = [&](bench::Buffer<float>& buffer, float value) {
        std::fill(data.begin(), data.end(), value);
        buffer.upload(data.data(), n);
    };
    if (op != StreamOp::mul)
        initialize(a, 1.0f);
    initialize(b, 2.0f);
    // add produces 3; a distinct sentinel catches a missing or partial kernel write.
    initialize(c, op == StreamOp::add ? -1.0f : 3.0f);
    session.sync();
    auto launch = [&] { launch_babelstream(op, a.get(), b.get(), c.get(), n, session.stream()); };
    if (op == StreamOp::nstream)
        session.measure_once(launch);
    else
        session.measure(launch);
    session.sync();
    const float expected = op == StreamOp::mul ? 12.0f :
        op == StreamOp::add                    ? 3.0f :
        op == StreamOp::triad                  ? 14.0f :
                                                 15.0f;
    auto& output = op == StreamOp::mul ? b : op == StreamOp::add ? c : a;
    output.download(data.data(), n);
    for (unsigned i = 0; i < n; ++i) {
        if (data[i] != expected) {
            std::fprintf(stderr, "transform %s mismatch at %u: %g vs %g\n", variant, i, data[i], expected);
            return 1;
        }
    }
    std::printf("PASS %s %u\n", variant, n);
    return 0;
}

inline int run_babelstream_case(int argc, char** argv)
{
    if (argc != 3)
        return 2;
    const std::string_view variant(argv[1]);
    const std::string_view size_arg(argv[2]);
    StreamOp op;
    if (variant == "mul")
        op = StreamOp::mul;
    else if (variant == "add")
        op = StreamOp::add;
    else if (variant == "triad")
        op = StreamOp::triad;
    else if (variant == "nstream")
        op = StreamOp::nstream;
    else
        return 2;
    unsigned n{};
    const auto parsed = std::from_chars(size_arg.data(), size_arg.data() + size_arg.size(), n);
    if (parsed.ec != std::errc{} || parsed.ptr != size_arg.data() + size_arg.size() || n == 0 || n > (1u << 31))
        return 2;
    return measure_babelstream(op, n, argv[1]);
}
