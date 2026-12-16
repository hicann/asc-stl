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
void launch(int, const unsigned*, unsigned*, unsigned, void*);

int main(int argc, char** argv)
{
    constexpr const char* names[] = {"range256", "range1000"};
    micro::Args a{};
    if (!micro::parse(argc, argv, names, a))
        return 2;
    return micro::words(
        a, argv[1], a.n, size_t(a.n) * 16, micro::init_minstd_seeds,
        [&](const auto& in, const auto& out) {
            const unsigned span = a.variant == 0 ? 256 : 1000;
            const unsigned mask = a.variant == 0 ? 255 : 1023;
            // minstd_rand outputs [1,2147483646]. Discard the incomplete top bucket.
            const unsigned limit = 2147483646u & ~mask;
            for (unsigned i = 0; i < a.n; ++i) {
                uint64_t state = in[i];
                for (unsigned j = 0; j < 16; ++j) {
                    unsigned sample;
                    do {
                        state = (state * 48271) % 2147483647u;
                        sample = static_cast<unsigned>(state) - 1;
                    } while (sample >= limit || (sample & mask) >= span);
                    if (out[16 * i + j] != (sample & mask))
                        return false;
                }
            }
            return true;
        },
        launch);
}
