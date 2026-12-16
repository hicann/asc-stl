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
#include <asc/std/bit>
#include <cmath>
#include <complex>
#include "../../support/micro_host.hpp"
void launch(int, const unsigned*, unsigned*, unsigned, void*);

int main(int argc, char** argv)
{
    constexpr const char* names[] = {"mul", "div"};
    micro::Args a{};
    if (!micro::parse(argc, argv, names, a))
        return 2;
    return micro::words(
        a, argv[1], size_t(a.n) * 4, size_t(a.n) * 2,
        [](auto& in) {
            for (unsigned i = 0; i < in.size(); ++i) {
                float value = (static_cast<int>(micro::seed(i) % 127) - 63) * 0.125f;
                if (i % 4 == 2)
                    value = 1.0f + std::fabs(value);
                in[i] = asc::std::bit_cast<unsigned>(value);
            }
        },
        [&](const auto& in, const auto& out) {
            for (unsigned i = 0; i < a.n; ++i) {
                const auto read = [](const auto& words, unsigned index) {
                    return std::complex<double>(
                        asc::std::bit_cast<float>(words[index]), asc::std::bit_cast<float>(words[index + 1]));
                };
                const auto x = read(in, 4 * i);
                const auto y = read(in, 4 * i + 2);
                const auto observed = read(out, 2 * i);
                std::complex<double> z;
                if (a.variant == 0) {
                    z = x * y;
                } else {
                    if (y == 0.0)
                        return false;
                    z = x / y;
                }
                if (!(std::fabs(observed.real() - z.real()) <= 2e-6 * (1 + std::fabs(z.real())) &&
                        std::fabs(observed.imag() - z.imag()) <= 2e-6 * (1 + std::fabs(z.imag()))))
                    return false;
            }
            return true;
        },
        launch);
}
