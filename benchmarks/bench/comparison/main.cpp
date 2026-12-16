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
#include "../../support/chain_host.hpp"

using namespace chain_bench;
void launch_chain(Op op, const State* input, State* result, unsigned n, void* stream);

int main(int argc, char** argv)
{
    constexpr Variant cases[] = {{"isless", Op::isless}, {"islessequal", Op::islessequal}, {"isgreater", Op::isgreater},
        {"isgreaterequal", Op::isgreaterequal}, {"islessgreater", Op::islessgreater}};
    return run_chain(argc, argv, cases, launch_chain);
}
