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
#include "fp32_math.hpp"
#include <asc/std/cmath>
#include <asc/std/bit>
namespace math_bench {
template <Function F>
CANN_ASC_STL_API float evaluate(float x, float b, float c)
{
    if constexpr (F == Function::exp)
        return asc::std::exp(x);
    if constexpr (F == Function::exp2)
        return asc::std::exp2(x);
    if constexpr (F == Function::expm1)
        return asc::std::expm1(x);
    if constexpr (F == Function::log)
        return asc::std::log(x);
    if constexpr (F == Function::log2)
        return asc::std::log2(x);
    if constexpr (F == Function::log10)
        return asc::std::log10(x);
    if constexpr (F == Function::log1p)
        return asc::std::log1p(x);
    if constexpr (F == Function::sin)
        return asc::std::sin(x);
    if constexpr (F == Function::cos)
        return asc::std::cos(x);
    if constexpr (F == Function::tan)
        return asc::std::tan(x);
    if constexpr (F == Function::sqrt)
        return asc::std::sqrt(x);
    if constexpr (F == Function::fma)
        return asc::std::fma(x, b, c);
}

template <Function F>
__global__ void math_kernel(const float* a, const float* b, const float* c, float* out, int n)
{
    for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < n; i += gridDim.x * blockDim.x) {
        if constexpr (F == Function::fma)
            out[i] = evaluate<F>(a[i], b[i], c[i]);
        else
            out[i] = evaluate<F>(a[i], 0, 0);
    }
}

template <Function F>
__global__ void throughput_chain(float* out, float* last_input, int n)
{
    const unsigned id = blockIdx.x * blockDim.x + threadIdx.x;
    if (id >= static_cast<unsigned>(n))
        return;
    float a = asc::std::fma(static_cast<float>(id), 1e-4f, 1.0f) + 0.0002f;
    float b = asc::std::fma(static_cast<float>(id), 0.0007f, 1.5f);
    float c = 0.5f;
    // The 1024th evaluation is kept outside the loop so the host can verify the
    // actual last operand as well as the result without recording every step.
    for (int i = 1; i < 1024; ++i) {
        const float value = evaluate<F>(a, b, c);
        const unsigned low = asc::std::bit_cast<unsigned>(value) & 1u;
        a = asc::std::bit_cast<float>(asc::std::bit_cast<unsigned>(a) ^ low);
        if constexpr (F == Function::fma) {
            b = asc::std::bit_cast<float>(asc::std::bit_cast<unsigned>(b) ^ low);
            c = asc::std::bit_cast<float>(asc::std::bit_cast<unsigned>(c) ^ low);
        }
    }
    out[id] = evaluate<F>(a, b, c);
    last_input[id] = a;
}

template <Function F>
void launch(const float* a, const float* b, const float* c, float* out, int n, float* last_input, void* stream)
{
    if (last_input) {
        throughput_chain<F><<<(n + 255) / 256, 256, 0, stream>>>(out, last_input, n);
        return;
    }
    const int needed = (n + 255) / 256;
    const int blocks = needed < 128 ? needed : 128;
    math_kernel<F><<<blocks, 256, 0, stream>>>(a, b, c, out, n);
}
}  // namespace math_bench
