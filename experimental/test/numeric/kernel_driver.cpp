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
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

#ifndef ASC_STL_TEST_RECORD_STRIDE
#define ASC_STL_TEST_RECORD_STRIDE 1
#endif

void run_checked_kernel(void* stream, unsigned* out);

void run_numeric_contracts(void* stream, unsigned* out);

struct Contract {
    const char* name;
    unsigned expected;
};

constexpr Contract contracts[] = {
    {"5-2 flag=1", 3}, {"5-2 flag=0", 2}, {"no-borrow flag (1)", 1}, {"no-borrow flag (0)", 1},
    {"low word", 0xffffffffu}, {"low carry", 0}, {"high word", 0}, {"high carry", 1},
    {"offset lane 1", 0}, {"offset lane 4", 1}, {"iota lane 1", 13}, {"iota lane 4", 22}, {"masked lane", 0},
    {"sum lane 0", 5}, {"sum lane 1", 0}, {"maximum lane 0", 4}, {"maximum index bits", 4},
    {"first product low word", 0}, {"first product high word", 1}, {"second product low word", 4195328},
    {"second product high word", 1}, {"odd source layout", 301}, {"empty sum", 0}, {"empty minimum", 0xffffffffu},
    {"signed product low", 0xffffffebu}, {"signed product high", 0xffffffffu},
    {"second signed lane", 0xffffffebu}, {"inactive product", 0},
    {"invalid cast part", 0}, {"invalid product part", 0}, {"fourth byte", 100u << 24}, {"round upward", 3},
    {"saturating cast", 65535}, {"truncating cast", 4464},
    {"histogram", 1}, {"cumulative histogram", 1}, {"histogram shape", 1}, {"cumulative shape", 1},
    {"histogram capacity", 1}, {"default histogram count", 1}, {"default cumulative count", 1},
    {"extra histogram bin", 1}, {"extra cumulative bin", 1}, {"256-element mean", 1}, {"signed mean", 1}, {"8-bit mean", 1}, {"32-bit mean", 1},
    {"unsupported UB cast", 1}, {"axis 0 sum", 1}, {"axis 1 argmax", 1}, {"inclusive scan", 1},
    {"UB multiply-add", 1}, {"XOR sum", 1}, {"empty XOR sum", 1}, {"axis 1 value/index", 1},
    {"last 8-bit index", 1}, {"narrow argmin", 1}, {"narrow row argmax", 1}, {"invalid output rank", 1}
};

constexpr Contract rounding[] = {{"round 2.5", 2}, {"round 3.5", 4}};
constexpr unsigned rounding_offset = 128;
static_assert(std::size(contracts) <= rounding_offset);

static void check(aclError status, const char* operation)
{
    if (status != ACL_SUCCESS) {
        std::fprintf(stderr, "%s failed (%d)\n", operation, static_cast<int>(status));
        std::exit(1);
    }
}

int main(int argc, char** argv)
{
    constexpr unsigned stride = ASC_STL_TEST_RECORD_STRIDE;
    std::array<unsigned, 32 * stride + rounding_offset + std::size(rounding)> output{};
    output.fill(0xdeadbeefu);
    unsigned* device = nullptr;
    aclrtStream stream = nullptr;
    check(aclInit(nullptr), "aclInit");
    check(aclrtSetDevice(0), "aclrtSetDevice");
    check(aclrtCreateStream(&stream), "aclrtCreateStream");
    check(aclrtMalloc(reinterpret_cast<void**>(&device), sizeof(output), ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc");
    check(aclrtMemcpy(device, sizeof(output), output.data(), sizeof(output), ACL_MEMCPY_HOST_TO_DEVICE), "copy input");
    run_checked_kernel(stream, device);
    run_numeric_contracts(stream, device + 32 * stride);
    std::fprintf(stderr, "kernel submitted\n");
    const bool hardware = argc == 2 && std::strcmp(argv[1], "--hardware") == 0;
    check(hardware ? aclrtSynchronizeStreamWithTimeout(stream, 15000) : aclrtSynchronizeStream(stream), "synchronize");
    check(aclrtMemcpy(output.data(), sizeof(output), device, sizeof(output), ACL_MEMCPY_DEVICE_TO_HOST), "copy output");
    bool passed = true;
    for (unsigned i = 0; i < 32; ++i) {
        if (output[i * stride] != i + 1) {
            std::fprintf(stderr, "Mismatch at lane %u: expected %u, got %u\n", i, i + 1, output[i * stride]);
            passed = false;
        }
    }
    const auto verify = [&](const auto& cases, unsigned offset) {
        for (unsigned i = 0; i < std::size(cases); ++i) {
            const unsigned actual = output[32 * stride + offset + i];
            if (actual != cases[i].expected) {
                std::fprintf(stderr, "%s: expected %u, got %u\n", cases[i].name, cases[i].expected, actual);
                passed = false;
            }
        }
    };
    verify(contracts, 0);
    verify(rounding, rounding_offset);
    check(aclrtFree(device), "aclrtFree");
    check(aclrtDestroyStream(stream), "aclrtDestroyStream");
    check(aclrtResetDevice(0), "aclrtResetDevice");
    check(aclFinalize(), "aclFinalize");
    if (passed)
        std::puts("EXPERIMENTAL_KERNEL_PASS");
    return passed ? 0 : 1;
}
