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
#include "../../support/micro_host.hpp"
void launch(int*, int*, unsigned, unsigned, unsigned, void*);
int main(int argc, char** argv)
{
    constexpr const char* names[] = {"shared", "distributed"};
    micro::Args a{};
    if (!micro::parse(argc, argv, names, a) || a.n == 0)
        return 2;
    constexpr unsigned max_blocks = 64;
    const unsigned blocks = std::min(max_blocks, 1u + (a.n - 1u) / 256u);
    const unsigned buckets = a.variant == 0 ? 1 : 32;
    const size_t count = blocks * buckets;
    bench::Session session;
    bench::Buffer<int> counters(count);
    bench::Buffer<int> tickets(a.n);
    session.measure([&] { launch(counters.get(), tickets.get(), a.n, blocks, buckets, session.stream()); });
    std::vector<int> totals(count);
    std::vector<int> old(a.n);
    counters.download(totals.data(), count);
    tickets.download(old.data(), a.n);
    std::vector<unsigned> expected(count);
    std::vector<unsigned> offset(count);
    std::vector<bool> seen(a.n);
    // Only a full grid wraps. In a smaller grid, i / 256 is already the block index.
    auto group = [buckets](unsigned i) { return ((i / 256) % max_blocks) * buckets + ((i % 256) % buckets); };
    for (unsigned i = 0; i < a.n; ++i)
        ++expected[group(i)];
    for (unsigned b = 0; b < count; ++b) {
        if (totals[b] != static_cast<int>(expected[b]))
            return micro::finish(false, argv[1], a.n);
        if (b)
            offset[b] = offset[b - 1] + expected[b - 1];
    }
    for (unsigned i = 0; i < a.n; ++i) {
        unsigned b = group(i);
        if (old[i] < 0 || unsigned(old[i]) >= expected[b] || seen[offset[b] + old[i]])
            return micro::finish(false, argv[1], a.n);
        seen[offset[b] + old[i]] = true;
    }
    return micro::finish(true, argv[1], a.n);
}
