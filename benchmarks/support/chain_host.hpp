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
#include "chain_case.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstring>
#include <asc/std/bit>
#include <string_view>
#include <vector>

namespace chain_bench {
inline State seed(Op op, unsigned i)
{
    if (op >= Op::isless && op <= Op::fmax)
        return {asc::std::bit_cast<std::uint32_t>(float(int(i % 17) - 8) * 1.125f),
            asc::std::bit_cast<std::uint32_t>(float(i % 23 + 1) * 0.75f)};
    constexpr std::uint64_t seeds[] = {0, 0x8000000000000000ull, 1, 0x7ff0000000000000ull, 0xfff0000000000000ull,
        0x7ff800000000001full, 0xbfe0000000000000ull, 0x3ff1400000000000ull};
    return {seeds[i % 8], 0};
}
inline State reference_binary(Op op, State s)
{
    auto bits = static_cast<std::uint32_t>(s.x);
    float x = asc::std::bit_cast<float>(bits);
    float y = asc::std::bit_cast<float>(static_cast<std::uint32_t>(s.y));
    std::uint32_t next = 0;
    switch (op) {
        case Op::isless:
            next = bits + (x < y);
            break;
        case Op::islessequal:
            next = bits + (x <= y);
            break;
        case Op::isgreater:
            next = bits + (x > y);
            break;
        case Op::isgreaterequal:
            next = bits + (x >= y);
            break;
        case Op::islessgreater:
            next = bits + ((x < y) || (x > y));
            break;
        case Op::fmin:
            next = asc::std::bit_cast<std::uint32_t>(std::fmin(x, y)) ^ (bits >> 7);
            break;
        case Op::fmax:
            next = asc::std::bit_cast<std::uint32_t>(std::fmax(x, y)) ^ (bits >> 7);
            break;
        default:
            break;
    }
    return {s.y, next};
}

inline State reference(Op op, State s)
{
    if (op >= Op::isless && op <= Op::fmax)
        return reference_binary(op, s);
    // Classify binary64 with integers, independently of the device math implementation.
    auto mag = s.x & 0x7fffffffffffffffull;
    constexpr auto inf = 0x7ff0000000000000ull;
    const bool normal = mag >= 0x0010000000000000ull && mag < inf;
    int code = 0;
    switch (op) {
        case Op::fabs:
            return {mag ^ ((s.x >> 7) | (s.x << 57)), s.y};
        case Op::isnan:
            code = mag > inf;
            break;
        case Op::isfinite:
            code = mag < inf;
            break;
        case Op::isinf:
            code = mag == inf;
            break;
        case Op::isnormal:
            code = normal;
            break;
        case Op::fpclassify:
            code = mag > inf ? FP_NAN :
                mag == inf   ? FP_INFINITE :
                mag == 0     ? FP_ZERO :
                normal       ? FP_NORMAL :
                               FP_SUBNORMAL;
            break;
        default:
            break;
    }
    return {s.x + code, s.y};
}

template <size_t M, class Launch>
int run_chain(int argc, char** argv, const Variant (&variants)[M], Launch launch)
{
    if (argc != 3)
        return 2;
    auto variant = std::find_if(variants, variants + M, [&](Variant v) { return std::string_view(v.name) == argv[1]; });
    unsigned n = 0;
    const char* end = argv[2] + std::strlen(argv[2]);
    auto parsed = std::from_chars(argv[2], end, n);
    if (variant == variants + M || parsed.ec != std::errc{} || parsed.ptr != end || n == 0 || n > (1u << 20))
        return 2;
    bench::Session session;
    std::vector<State> input(n);
    std::vector<State> result(n);
    for (unsigned i = 0; i < n; ++i)
        input[i] = seed(variant->op, i);
    bench::Buffer<State> src(n);
    bench::Buffer<State> dst(n);
    src.upload(input.data(), n);
    session.measure([&] { launch(variant->op, src.get(), dst.get(), n, session.stream()); });
    dst.download(result.data(), n);
    // The seed patterns repeat every 391 lanes (17 x 23), or 8 for unary classification.
    unsigned period = (variant->op >= Op::isless && variant->op <= Op::fmax) ? 391u : 8u;
    std::vector<State> golden(std::min(n, period));
    for (unsigned i = 0; i < golden.size(); ++i) {
        State s = input[i];
        for (unsigned j = 0; j < steps; ++j)
            s = reference(variant->op, s);
        golden[i] = s;
    }
    for (unsigned i = 0; i < n; ++i) {
        const auto expected = golden[i % period];
        if (result[i].x != expected.x || result[i].y != expected.y) {
            std::fprintf(stderr, "chain mismatch at %u: got %llx/%llx expected %llx/%llx\n", i,
                (unsigned long long)result[i].x, (unsigned long long)result[i].y, (unsigned long long)expected.x,
                (unsigned long long)expected.y);
            return 1;
        }
    }
    std::printf("PASS %s %u\n", argv[1], n);
    return 0;
}
}  // namespace chain_bench
