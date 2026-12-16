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
    constexpr const char* names[] = {"contiguous", "strided", "manual-contiguous", "manual-strided"};
    micro::Args a{};
    if (!micro::parse(argc, argv, names, a))
        return 2;
    const unsigned rows = (a.n + 31) / 32;
    return micro::words(
        a, argv[1], size_t(rows) * 32, a.n,
        [](auto& in) {
            for (unsigned i = 0; i < in.size(); ++i)
                in[i] = micro::seed(i);
        },
        [&](const auto& in, const auto& out) {
            for (unsigned i = 0; i < a.n; ++i)
                if (out[i] != in[(a.variant & 1) ? (i % 32) * rows + i / 32 : i])
                    return false;
            return true;
        },
        launch);
}
