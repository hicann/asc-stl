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
#include <array>
#include <vector>

template <class T>
void launch_fib(const T*, T*, unsigned, void*);

template <class T>
int run_fib_typed(const char* variant, unsigned n)
{
    // F(max(k-1,0)), tabulated independently of the device recurrence.
    constexpr std::array<std::uint32_t, 43> reference{{0, 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610,
        987, 1597, 2584, 4181, 6765, 10946, 17711, 28657, 46368, 75025, 121393, 196418, 317811, 514229, 832040, 1346269,
        2178309, 3524578, 5702887, 9227465, 14930352, 24157817, 39088169, 63245986, 102334155, 165580141}};
    bench::Session session;
    bench::Buffer<T> input(n);
    bench::Buffer<T> output(n);
    {
        std::vector<T> data(n);
        for (unsigned i = 0; i < n; ++i)
            data[i] = static_cast<T>(selection_bits(i) % 43);
        input.upload(data.data(), n);
    }
    std::vector<T> out(n, std::numeric_limits<T>::max());
    output.upload(out.data(), n);
    session.sync();
    session.measure([&] { launch_fib(input.get(), output.get(), n, session.stream()); });
    session.sync();
    output.download(out.data(), n);
    for (unsigned i = 0; i < n; ++i) {
        if (out[i] != reference[selection_bits(i) % 43]) {
            std::fprintf(stderr, "fib mismatch at %u\n", i);
            return 1;
        }
    }
    std::printf("PASS %s %u\n", variant, n);
    return 0;
}
inline int run_fib(int argc, char** argv)
{
    if (argc != 3)
        return 2;
    const std::string_view dtype(argv[1]);
    const std::string_view s(argv[2]);
    unsigned n{};
    auto p = std::from_chars(s.data(), s.data() + s.size(), n);
    if (p.ec != std::errc{} || p.ptr != s.data() + s.size() || !n || n > (1u << 28))
        return 2;
    if (dtype == "u32")
        return run_fib_typed<std::uint32_t>(argv[1], n);
    if (dtype == "u64")
        return run_fib_typed<std::uint64_t>(argv[1], n);
    return 2;
}
