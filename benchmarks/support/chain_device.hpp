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
#include "chain_case.hpp"
#include <asc/std/bit>
#include <asc/std/cmath>
#define asc_stl_lib_bench_chain_device CANN_ASC_STL_API

namespace chain_bench {
template <Op op>
asc_stl_lib_bench_chain_device State binary_step(State s)
{
    const auto bits = static_cast<std::uint32_t>(s.x);
    const float x = asc::std::bit_cast<float>(bits);
    const float y = asc::std::bit_cast<float>(static_cast<std::uint32_t>(s.y));
    std::uint32_t next;
    if constexpr (op == Op::fmin || op == Op::fmax) {
        float value;
        if constexpr (op == Op::fmin)
            value = asc::std::fmin(x, y);
        else
            value = asc::std::fmax(x, y);
        next = asc::std::bit_cast<std::uint32_t>(value) ^ (bits >> 7);
    } else {
        bool value;
        if constexpr (op == Op::isless)
            value = asc::std::isless(x, y);
        if constexpr (op == Op::islessequal)
            value = asc::std::islessequal(x, y);
        if constexpr (op == Op::isgreater)
            value = asc::std::isgreater(x, y);
        if constexpr (op == Op::isgreaterequal)
            value = asc::std::isgreaterequal(x, y);
        if constexpr (op == Op::islessgreater)
            value = asc::std::islessgreater(x, y);
        next = bits + value;
    }
    return {s.y, next};
}

template <Op op>
asc_stl_lib_bench_chain_device State step(State s)
{
    // The ASC comparison facade accepts float operands.
    if constexpr (op >= Op::isless && op <= Op::fmax) {
        return binary_step<op>(s);
    } else {
        const double x = asc::std::bit_cast<double>(s.x);
        if constexpr (op == Op::fabs) {
            return {asc::std::bit_cast<std::uint64_t>(asc::std::fabs(x)) ^ ((s.x >> 7) | (s.x << 57)), s.y};
        } else {
            int value;
            if constexpr (op == Op::isnan)
                value = asc::std::isnan(x);
            if constexpr (op == Op::fpclassify)
                value = asc::std::fpclassify(x);
            if constexpr (op == Op::isfinite)
                value = asc::std::isfinite(x);
            if constexpr (op == Op::isinf)
                value = asc::std::isinf(x);
            if constexpr (op == Op::isnormal)
                value = asc::std::isnormal(x);
            return {s.x + value, s.y};
        }
    }
}

template <Op op>
__global__ void fp_chain_kernel(const State* inputs, State* outputs, unsigned n)
{
    const unsigned lane = blockIdx.x * blockDim.x + threadIdx.x;
    if (lane >= n)
        return;
    State value = inputs[lane];
#pragma unroll 1
    for (unsigned j = 0; j < steps; ++j)
        value = step<op>(value);
    outputs[lane] = value;
}

template <Op op>
void launch_fp(const State* inputs, State* outputs, unsigned n, void* stream)
{
    fp_chain_kernel<op><<<(n + 255) / 256, 256, 0, stream>>>(inputs, outputs, n);
}
}  // namespace chain_bench
#undef asc_stl_lib_bench_chain_device
