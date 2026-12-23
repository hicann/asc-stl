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

#include <acl/acl.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <limits>

void launch_int4(int32_t*, int32_t*, unsigned, void*);

namespace {
constexpr unsigned lanes = 64;
constexpr unsigned words = 3 * lanes;
constexpr unsigned blocks = 14;
using Data = std::array<int32_t, words * blocks>;

void prepare(Data& inputs)
{
    constexpr int32_t limits[] = {INT32_MIN, -65536, -32769, -32768, -9, -8, -7, -1,
        0, 1, 6, 7, 8, 32767, 32768, INT32_MAX};
    for (unsigned b = 0; b < blocks; ++b) {
        auto* data = inputs.data() + b * words;
        auto* bytes = reinterpret_cast<unsigned char*>(data + 2 * lanes);
        for (unsigned i = 0; i < lanes; ++i) {
            // Eight full blocks enumerate every possible pair of INT4 codes.
            const unsigned pair = b * 32 + i / 2;
            const int code = (pair >> (4 * (i % 2))) & 15;
            data[i] = b < 8 ? (code < 8 ? code : code - 16) : limits[i % 16];
            data[lanes + i] = b <= 8 || (b == 9 && i < 63) || (b == 10 && i == 0) ||
                (b == 11 && i % 3 == 1) || (b == 12 && i % 2 == 1);
        }
        for (unsigned j = 0; j < 256; ++j) {
            bytes[j] = j < 32 ? static_cast<unsigned char>(b * 32 + j) : 0xab;
        }
    }
}

bool verify(const Data& inputs, const Data& outputs)
{
    for (unsigned b = 0; b < blocks; ++b) {
        const auto* src = inputs.data() + b * words;
        const auto* dst = outputs.data() + b * words;
        const auto* raw = reinterpret_cast<const unsigned char*>(src + 2 * lanes);
        const auto* packed = reinterpret_cast<const unsigned char*>(dst);
        for (unsigned i = 0; i < lanes; ++i) {
            const bool active = src[lanes + i] != 0;
            const unsigned shift = (i % 2) * 4;
            const int code = (raw[i / 2] >> shift) & 15;
            const int decoded = active ? (code < 8 ? code : code - 16) : 0;
            const int clipped = active ? std::clamp<int32_t>(src[i], -8, 7) : 0;
            if (((packed[i / 2] >> shift) & 15) != (clipped & 15) ||
                dst[lanes + i] != decoded || dst[2 * lanes + i] != clipped) {
                std::fprintf(stderr, "block=%u lane=%u src=%d packed=%02x decoded=%d restored=%d expected=%d,%d\n",
                    b, i, src[i], packed[i / 2], dst[lanes + i], dst[2 * lanes + i], decoded, clipped);
                return false;
            }
        }
        for (unsigned i = 32; i < 256; ++i) {
            if (packed[i] != 0) {
                std::fprintf(stderr, "block=%u byte=%u unexpected padding=%02x\n", b, i, packed[i]);
                return false;
            }
        }
    }
    return true;
}
}  // namespace

int main()
{
    Data inputs{}, outputs{};
    prepare(inputs);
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
    launch_int4(static_cast<int32_t*>(src), static_cast<int32_t*>(dst), blocks, stream);
    const bool ok = aclrtSynchronizeStreamWithTimeout(stream, 20000) == ACL_SUCCESS &&
        aclrtMemcpy(outputs.data(), sizeof(outputs), dst, sizeof(outputs), ACL_MEMCPY_DEVICE_TO_HOST) == ACL_SUCCESS &&
        verify(inputs, outputs);
    aclrtFree(dst);
    aclrtFree(src);
    aclrtDestroyStream(stream);
    aclrtResetDevice(0);
    aclFinalize();
    if (ok) {
        std::puts("INT4 vector conversions passed");
    }
    return ok ? 0 : 1;
}
