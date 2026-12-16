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
#include <cstdint>
#include <cstdio>
#include <limits>
#include <string_view>
#include <vector>

namespace micro {
struct Args {
    int variant;
    unsigned n;
};
template <size_t K>
bool parse(int argc, char** argv, const char* const (&names)[K], Args& a)
{
    if (argc != 3)
        return false;
    const auto it = std::find(names, names + K, std::string_view(argv[1]));
    const std::string_view s(argv[2]);
    const auto result = std::from_chars(s.data(), s.data() + s.size(), a.n);
    if (it == names + K || result.ec != std::errc{} || result.ptr != s.end() || !a.n || a.n > (1u << 25))
        return false;
    a.variant = static_cast<int>(it - names);
    return true;
}
inline int finish(bool ok, const char* variant, unsigned n)
{
    std::printf("%s %s %u\n", ok ? "PASS" : "FAIL", variant, n);
    return ok ? 0 : 1;
}
inline unsigned seed(unsigned i)
{
    unsigned x = i + 1;
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}
inline void init_minstd_seeds(std::vector<unsigned>& in)
{
    for (unsigned i = 0; i < in.size(); ++i)
        in[i] = 1u + seed(i) % 2147483646u;
}
// Input/output are independent logical words. A case chooses its words per work item.
template <class Init, class Check, class Launch>
int words(Args a, const char* name, size_t in_count, size_t out_count, Init init, Check check, Launch launch)
{
    bench::Session session;
    std::vector<unsigned> input(in_count);
    std::vector<unsigned> observed(out_count, 0xa5a5a5a5u);
    init(input);
    bench::Buffer<unsigned> in(in_count);
    bench::Buffer<unsigned> out(out_count);
    in.upload(input.data(), in_count);
    out.upload(observed.data(), out_count);
    session.sync();
    session.measure([&] { launch(a.variant, in.get(), out.get(), a.n, session.stream()); });
    out.download(observed.data(), out_count);
    return finish(check(input, observed), name, a.n);
}
}  // namespace micro
