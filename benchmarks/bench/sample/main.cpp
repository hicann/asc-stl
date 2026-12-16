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
#include "../../support/bench_host.hpp"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <numeric>
#include <string_view>
#include <vector>

void launch_sample(const int*, int, int*, int, bool, void*);

int main(int argc, char** argv)
{
    if (argc != 3)
        return 2;
    const std::string_view size(argv[2]);
    std::string_view variant(argv[1]);
    const bool unique_ids = variant.size() > 4 && variant.substr(variant.size() - 4) == "-ids";
    if (unique_ids)
        variant.remove_suffix(4);
    const bool philox = variant.substr(0, 7) == "philox-";
    if (!philox && variant.substr(0, 7) != "minstd-")
        return 2;
    variant.remove_prefix(7);
    const int k = variant == "k64" ? 64 : variant == "k4096" ? 4096 : 0;
    int n = 0;
    const auto p = std::from_chars(size.data(), size.data() + size.size(), n);
    if (!k || p.ec != std::errc{} || p.ptr != size.data() + size.size() || n < 1 || n > (1 << 22))
        return 2;
    std::vector<int> population(n, 0);
    std::vector<int> host(k + 1, -1);
    if (unique_ids)
        std::iota(population.begin(), population.end(), 0);
    bench::Session session;
    bench::Buffer<int> in(n);
    bench::Buffer<int> out(k + 1);
    in.upload(population.data(), n);
    out.upload(host.data(), host.size());
    session.measure([&] { launch_sample(in.get(), n, out.get(), k, philox, session.stream()); });
    out.download(host.data(), host.size());
    const int count = std::min(k, n);
    if (host[k] != count) {
        std::fprintf(stderr, "sample returned %d items, expected %d (output[0]=%d)\n", host[k], count, host[0]);
        return 1;
    }
    for (int i = 0; i < k; ++i) {
        const bool valid = i >= count ? host[i] == -1 :
            unique_ids                ? host[i] >= 0 && host[i] < n && (!i || host[i - 1] < host[i]) :
                                        host[i] == 0;
        if (!valid) {
            std::fprintf(
                stderr, "unexpected sample output[%d]=%d (n=%d, k=%d, ids=%d)\n", i, host[i], n, k, int(unique_ids));
            return 1;
        }
    }
    std::printf("PASS %s %d\n", argv[1], n);
}
