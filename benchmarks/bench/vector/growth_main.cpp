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
void launch(int, const unsigned*, unsigned*, unsigned*, unsigned, void*);
int main(int argc, char** argv)
{
    constexpr const char* cases[] = {"reserve", "growth"};
    micro::Args a{};
    if (!micro::parse(argc, argv, cases, a))
        return 2;
    bench::Session s;
    bench::Buffer<unsigned> arena(size_t(a.n) * 1024);
    bench::Buffer<unsigned> device_in(a.n);
    bench::Buffer<unsigned> device_out(size_t(a.n) * 34);
    std::vector<unsigned> input(a.n);
    std::vector<unsigned> output(size_t(a.n) * 34);
    for (unsigned i = 0; i < a.n; ++i)
        input[i] = micro::seed(i);
    device_in.upload(input.data(), a.n);
    s.sync();
    s.measure([&] { launch(a.variant, device_in.get(), device_out.get(), arena.get(), a.n, s.stream()); });
    device_out.download(output.data(), output.size());
    for (unsigned i = 0; i < a.n; ++i) {
        if (output[34 * i] != 32 || !output[34 * i + 1] || (a.variant == 0 && output[34 * i + 1] != 1))
            return micro::finish(false, argv[1], a.n);
        for (unsigned j = 0; j < 32; ++j)
            if (output[34 * i + 2 + j] != input[i] + j)
                return micro::finish(false, argv[1], a.n);
    }
    std::printf("allocations per vector: %u\n", output[1]);
    return micro::finish(true, argv[1], a.n);
}
