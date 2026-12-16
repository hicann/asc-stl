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
    constexpr const char* names[] = {"left65", "right65", "left129", "right129"};
    micro::Args a{};
    if (!micro::parse(argc, argv, names, a))
        return 2;
    return micro::words(
        a, argv[1], a.n, size_t(a.n) * 2,
        [](auto& in) {
            for (unsigned i = 0; i < in.size(); ++i)
                in[i] = micro::seed(i);
        },
        [&](const auto& in, const auto& out) {
            int width = a.variant < 2 ? 65 : 129;
            for (unsigned i = 0; i < a.n; ++i) {
                unsigned count = 0;
                unsigned signature = 0;
                int delta = int(1u + in[i] % 63u) * (a.variant % 2 == 0 ? -1 : 1);
                for (int k = 0; k < width; ++k) {
                    int src = k + delta;
                    if (src >= 0 && src < width && ((in[i] >> (src % 32)) & 1u)) {
                        ++count;
                        signature += k + 1;
                    }
                }
                if (out[2 * i] != count || out[2 * i + 1] != signature)
                    return false;
            }
            return true;
        },
        launch);
}
