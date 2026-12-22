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
#include <numeric>
#include <vector>

void launch_partition_test(const int*, int*, unsigned, unsigned, unsigned, int, bool&, void*);

inline int run_partition_test(int argc, char** argv)
{
    if (argc != 3) return 2;
    const std::string_view axis(argv[1]), arg(argv[2]);
    int percent = axis == "p01" ? 1 : axis == "p50" ? 50 : axis == "p100" ? 100 : 0;
    unsigned n{};
    auto p = std::from_chars(arg.data(), arg.data() + arg.size(), n);
    if (!percent || p.ec != std::errc{} || p.ptr != arg.data()+arg.size() || n < 2 || n > (1u<<28)) return 2;

    const int cutoff = std::min<unsigned>(n-1, static_cast<unsigned>((std::uint64_t(n) * percent) / 100));
    SelectionGrid grid(n);
    bench::Session session;
    bench::Buffer<int> input(n), flags(grid.partitions+1);
    std::vector<int> host(n);
    std::iota(host.begin(), host.end(), 0);
    input.upload(host.data(), n);
    bool answer = false;
    session.sync();
    session.measure([&] { launch_partition_test(input.get(),flags.get(),n,grid.span,grid.partitions,cutoff,answer,session.stream()); });
    session.sync();
    std::vector<int> result(grid.partitions+1);
    flags.download(result.data(),result.size());
    answer = result.back() != 0;
    if (!answer) return 1;
    // The sorted input is already partitioned for every tested threshold.
    // Exercise a cross-partition violation with predicates false,true outside profiling.
    const int negative[] = {1,0};
    input.upload(negative,2);
    launch_partition_test(input.get(),flags.get(),2,1,2,1,answer,session.stream());
    session.sync();
    int smoke[3];
    flags.download(smoke,3);
    answer = smoke[2] != 0;
    if(answer) return 1;
    std::printf("PASS %s %u\n", argv[1], n);
    return 0;
}
