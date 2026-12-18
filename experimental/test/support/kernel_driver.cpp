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

#ifndef ASC_STL_TEST_RECORD_STRIDE
#define ASC_STL_TEST_RECORD_STRIDE 1
#endif

void run_checked_kernel(void* stream, unsigned* out);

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
    std::array<unsigned, 32 * stride> output{};
    unsigned* device = nullptr;
    aclrtStream stream = nullptr;
    check(aclInit(nullptr), "aclInit");
    check(aclrtSetDevice(0), "aclrtSetDevice");
    const bool hardware = argc == 2 && std::strcmp(argv[1], "--hardware") == 0;
#ifdef ASC_STL_TEST_OP_TIMEOUT_SECONDS
    if (hardware) {
        check(aclrtSetOpExecuteTimeOut(ASC_STL_TEST_OP_TIMEOUT_SECONDS), "aclrtSetOpExecuteTimeOut");
    }
#endif
    check(aclrtCreateStream(&stream), "aclrtCreateStream");
    check(aclrtMalloc(reinterpret_cast<void**>(&device), sizeof(output), ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc");
    check(aclrtMemcpy(device, sizeof(output), output.data(), sizeof(output), ACL_MEMCPY_HOST_TO_DEVICE), "copy input");
    run_checked_kernel(stream, device);
    std::fprintf(stderr, "kernel submitted\n");
    check(hardware ? aclrtSynchronizeStreamWithTimeout(stream, 15000) : aclrtSynchronizeStream(stream), "synchronize");
    check(aclrtMemcpy(output.data(), sizeof(output), device, sizeof(output), ACL_MEMCPY_DEVICE_TO_HOST), "copy output");
    bool passed = true;
    for (unsigned i = 0; i < 32; ++i) {
        if (output[i * stride] != i + 1) {
            std::fprintf(stderr, "Mismatch at lane %u: expected %u, got %u\n", i, i + 1, output[i * stride]);
            passed = false;
        }
    }
    check(aclrtFree(device), "aclrtFree");
    check(aclrtDestroyStream(stream), "aclrtDestroyStream");
    check(aclrtResetDevice(0), "aclrtResetDevice");
    check(aclFinalize(), "aclFinalize");
    if (passed)
        std::puts("EXPERIMENTAL_KERNEL_PASS");
    return passed ? 0 : 1;
}
