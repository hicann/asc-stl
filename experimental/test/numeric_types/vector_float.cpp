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

#include <asc/numeric_types>
#include <acl/acl.h>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <type_traits>

void launch_float(uint8_t*, uint8_t*, unsigned, void*);

namespace {
constexpr unsigned counts[] = {0, 1, 63, 64, 127, 128};
constexpr unsigned blocks = sizeof(counts) / sizeof(counts[0]);
constexpr unsigned row_bytes = 512;
constexpr unsigned rows = 27;
using Data = std::array<uint8_t, row_bytes * rows * blocks>;

template <class T>
void put(uint8_t* dst, unsigned i, float value)
{
    if constexpr (std::is_same_v<T, float>) {
        std::memcpy(dst + 4 * i, &value, sizeof(value));
    } else {
        auto code = asc::to_bits(asc::numeric_convert<T>(value));
        // The HiFloat8 hardware rna overload rounds ties away from zero.
        if constexpr (std::is_same_v<T, asc::hifloat8>) {
            if (value == 1.0625f || value == -1.0625f)
                code = value > 0 ? 0x09 : 0x89;
        }
        std::memcpy(dst + sizeof(code) * i, &code, sizeof(code));
    }
}

template <class Wide, class Narrow>
void reference(uint8_t* input, uint8_t* expected, unsigned count, unsigned& row)
{
    constexpr bool pairs = asc::numeric_format_traits<Narrow>::bits == 4;
    constexpr unsigned step = pairs ? 4 : sizeof(Wide) / sizeof(Narrow);
    constexpr float values[] = {1, -1.5f, 0.5f, 0, 1.5f, -0.5f, -1, 1.0625f, -1.0625f, 1.25f};
    // A BF16 to FP4 instruction selects complete adjacent pairs with the even mask bit.
    if constexpr (pairs)
        count += count % 2;
    for (unsigned pos = 0; pos < step; ++pos, ++row) {
        auto* x = input + row * row_bytes;
        auto* y = expected + row * row_bytes;
        for (unsigned i = 0; i < 256 / sizeof(Wide); ++i) {
            float in = values[i % 10];
            if (i == 21 && std::is_same_v<Narrow, asc::float16>)
                in = 1.00048828125f;  // Halfway between 1 and the next FP16.
            if (i == 21 && std::is_same_v<Narrow, asc::bfloat16>)
                in = 1.00390625f;  // Halfway between 1 and the next BF16.
            // Only exactly representable values go into the independent widening input.
            const float out = values[(i + 1) % 7];
            put<Wide>(x, i, in);
            if (i < count)
                put<Wide>(y + 256, i, out);
            if constexpr (pairs) {
                const unsigned j = step * (i / 2) + pos;
                const unsigned shift = 4 * (i % 2);
                x[256 + j] |= asc::to_bits(asc::numeric_convert<Narrow>(out)) << shift;
                if (i < count)
                    y[j] |= asc::to_bits(asc::numeric_convert<Narrow>(in)) << shift;
            } else {
                put<Narrow>(x + 256, step * i + pos, out);
                if (i < count)
                    put<Narrow>(y, step * i + pos, in);
            }
        }
    }
}

void prepare(Data& inputs, Data& expected)
{
    using namespace asc;
    for (unsigned b = 0; b < blocks; ++b) {
        auto* x = inputs.data() + b * row_bytes * rows;
        auto* y = expected.data() + b * row_bytes * rows;
        unsigned row = 0;
        reference<float, float16>(x, y, counts[b], row);
        reference<float, bfloat16>(x, y, counts[b], row);
        reference<float16, bfloat16>(x, y, counts[b], row);
        reference<float, float8_e4m3fn>(x, y, counts[b], row);
        reference<float, float8_e5m2>(x, y, counts[b], row);
        reference<float, hifloat8>(x, y, counts[b], row);
        reference<float16, hifloat8>(x, y, counts[b], row);
        reference<bfloat16, float4_e2m1>(x, y, counts[b], row);
        reference<bfloat16, float4_e1m2>(x, y, counts[b], row);
    }
}

bool verify(const Data& expected, const Data& actual)
{
    for (unsigned i = 0; i < actual.size(); ++i) {
        if (expected[i] != actual[i]) {
            std::fprintf(stderr, "count=%u row=%u byte=%u expected=%02x got=%02x\n", counts[i / (rows * row_bytes)],
                i / row_bytes % rows, i % row_bytes, expected[i], actual[i]);
            return false;
        }
    }
    return true;
}
}  // namespace

int main()
{
    Data inputs{}, outputs{}, expected{};
    prepare(inputs, expected);
    aclrtStream stream{};
    void* src = nullptr;
    void* dst = nullptr;
    if (aclInit(nullptr) != ACL_SUCCESS || aclrtSetDevice(0) != ACL_SUCCESS ||
        aclrtCreateStream(&stream) != ACL_SUCCESS ||
        aclrtMalloc(&src, sizeof(inputs), ACL_MEM_MALLOC_HUGE_FIRST) != ACL_SUCCESS ||
        aclrtMalloc(&dst, sizeof(outputs), ACL_MEM_MALLOC_HUGE_FIRST) != ACL_SUCCESS ||
        aclrtMemcpy(src, sizeof(inputs), inputs.data(), sizeof(inputs), ACL_MEMCPY_HOST_TO_DEVICE) != ACL_SUCCESS) {
        return 1;
    }
    launch_float(static_cast<uint8_t*>(src), static_cast<uint8_t*>(dst), blocks, stream);
    const bool ok = aclrtSynchronizeStreamWithTimeout(stream, 20000) == ACL_SUCCESS &&
        aclrtMemcpy(outputs.data(), sizeof(outputs), dst, sizeof(outputs), ACL_MEMCPY_DEVICE_TO_HOST) == ACL_SUCCESS &&
        verify(expected, outputs);
    aclrtFree(dst);
    aclrtFree(src);
    aclrtDestroyStream(stream);
    aclrtResetDevice(0);
    aclFinalize();
    if (ok) {
        std::puts("Floating-point vector conversions passed");
    }
    return ok ? 0 : 1;
}
