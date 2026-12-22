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
#include "search_types.hpp"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <numeric>
#include <functional>
#include <string_view>
#include <vector>

namespace search_bench {



struct Input {
    int elements;
    bool alternate;
};

template <Operation Op, class Run>
int main_case(int argc, char** argv, Run run)
{
    if (argc != 3) return 2;
    const std::string_view size_arg(argv[2]);
    int n = 0;
    const auto parsed = std::from_chars(size_arg.data(), size_arg.data() + size_arg.size(), n);
    if (parsed.ec != std::errc{} || parsed.ptr != size_arg.data() + size_arg.size()
        || n < (Op == Operation::adjacent ? 2 : 1) || n > (1 << 28)) return 2;

    std::string_view variant(argv[1]);
    bool alternate = false;
    if constexpr (Op == Operation::adjacent) {
        if (variant.substr(0, 3) == "eq-") variant.remove_prefix(3);
        else if (variant.substr(0, 8) == "greater-") {
            alternate = true;
            variant.remove_prefix(8);
        } else return 2;
    }
    if constexpr (Op == Operation::equal || Op == Operation::mismatch) {
        if (variant.substr(0, 5) == "iter-") variant.remove_prefix(5);
        else if (variant.substr(0, 6) == "range-") {
            alternate = true;
            variant.remove_prefix(6);
        } else return 2;
    }
    if constexpr (Op == Operation::heap || Op == Operation::heap_until || Op == Operation::sorted || Op == Operation::sorted_until) {
        if (variant.substr(0, 5) == "base-") variant.remove_prefix(5);
        else if (variant.substr(0, 5) == "pred-") {
            alternate = true;
            variant.remove_prefix(5);
        } else return 2;
    }
    int percent;
    if (variant == "p01") percent = 1;
    else if (variant == "p50") percent = 50;
    else if (variant == "p100") percent = 100;
    else return 2;
    const int prefix = static_cast<int>(static_cast<long long>(n) * percent / 100);
    std::vector<int> host(n);
    int expected;
    if constexpr (Op == Operation::adjacent) {
        std::iota(host.begin(), host.end(), 0);
        const int point = std::min(prefix, n - 2);
        host[point] = host[point + 1];
        expected = alternate ? n : point;
    } else if constexpr (Op == Operation::heap || Op == Operation::heap_until) {
        const int index = std::min(n - 1, prefix);
        if (index > 0) host[index] = 1;
        const auto found = std::is_heap_until(host.begin(), host.end());
        expected = Op == Operation::heap ? found == host.end() : static_cast<int>(found - host.begin());
    } else if constexpr (Op == Operation::sorted || Op == Operation::sorted_until) {
        std::iota(host.begin(), host.end(), 0);
        host[std::min(n - 1, prefix)] = -1;
        const auto found = Op == Operation::sorted && alternate
            ? std::is_sorted_until(host.begin(), host.end(), std::greater<int>{})
            : std::is_sorted_until(host.begin(), host.end());
        expected = Op == Operation::sorted ? found == host.end() : static_cast<int>(found - host.begin());
    } else {
        std::fill(host.begin() + prefix, host.end(), 1);
        if constexpr (Op == Operation::find || Op == Operation::mismatch) expected = prefix;
        if constexpr (Op == Operation::equal) expected = prefix == n;
        if constexpr (Op == Operation::all) expected = prefix == 0;
        if constexpr (Op == Operation::any) expected = prefix < n;
        if constexpr (Op == Operation::none) expected = prefix == n;
    }
    bench::Session session;
    bench::Buffer<int> input(n);
    input.upload(host.data(), n);
    const int observed = run(session, input.get(), Input{n, alternate});
    if (observed != expected) {
        std::fprintf(stderr, "%s N=%d: expected %d, observed %d\n", argv[1], n, expected, observed);
        return 1;
    }
    std::printf("PASS %s %d\n", argv[1], n);
    return 0;
}
}  // namespace search_bench
