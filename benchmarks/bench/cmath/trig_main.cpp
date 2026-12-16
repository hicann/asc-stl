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
#include "../../support/fp32_math_main.hpp"
using namespace math_bench;

int main(int argc, char** argv)
{
    constexpr Case cases[] = {
        {"sin", Function::sin, 0},
        {"cos", Function::cos, 0},
        {"tan", Function::tan, 0},
        {"sin-small", Function::sin, 1},
        {"sin-wide", Function::sin, 10000},
        {"cos-small", Function::cos, 1},
        {"cos-wide", Function::cos, 10000},
        {"tan-small", Function::tan, 1},
        {"tan-wide", Function::tan, 10000},
    };
    return run(argc, argv, cases);
}
