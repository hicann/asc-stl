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
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <string_view>
#include <vector>

// Generate reproducible integer inputs in [0, 42].
inline std::int32_t copy_input(std::uint32_t index)
{
    std::uint32_t v = index + 0x9e3779b9u;
    v = (v ^ (v >> 16)) * 0x85ebca6bu;
    v = (v ^ (v >> 13)) * 0xc2b2ae35u;
    return static_cast<std::int32_t>((v ^ (v >> 16)) % 43);
}

void launch_copy(bool counting, const std::int32_t* in, std::int32_t* out, unsigned n, void* stream);

inline int run_copy_case(int argc, char** argv)
{
    if (argc != 3) return 2;
    const std::string_view variant(argv[1]), size_arg(argv[2]);
    if (variant != "contiguous" && variant != "random_access") return 2;
    unsigned n{};
    const auto parsed = std::from_chars(size_arg.data(), size_arg.data() + size_arg.size(), n);
    if (parsed.ec != std::errc{} || parsed.ptr != size_arg.data() + size_arg.size() ||
        n == 0 || n > (1u << 28)) return 2;
    const bool counting = variant == "random_access";

    bench::Session session;
    bench::Buffer<std::int32_t> in(counting ? 1 : n), out(n);
    std::vector<std::int32_t> data(n, -1);
    out.upload(data.data(), n);
    if (!counting) {
        for (unsigned i = 0; i < n; ++i) data[i] = copy_input(i);
        in.upload(data.data(), n);
    }
    session.sync();
    session.measure([&] { launch_copy(counting, in.get(), out.get(), n, session.stream()); });
    session.sync();
    out.download(data.data(), n);
    for (unsigned i = 0; i < n; ++i) {
        const auto expected = counting ? static_cast<std::int32_t>(i) : copy_input(i);
        if (data[i] != expected) {
            std::fprintf(stderr, "copy %s mismatch at %u: %d vs %d\n", argv[1], i, int(data[i]), int(expected));
            return 1;
        }
    }
    std::printf("PASS %s %u\n", argv[1], n);
    return 0;
}
