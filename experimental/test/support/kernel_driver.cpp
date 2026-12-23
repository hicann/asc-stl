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
#include <cstring>

#include "kernel_driver_support.h"

#ifndef asc_stl_lib_test_record_stride
#define asc_stl_lib_test_record_stride 1
#endif

void run_checked_kernel(void* stream, unsigned* out);

int main(int argc, char** argv)
{
    using asc_stl_test::check_acl;
    constexpr unsigned stride = asc_stl_lib_test_record_stride;
    std::array<unsigned, 32 * stride> output{};
    unsigned* device = nullptr;
    aclrtStream stream = nullptr;
    check_acl(aclInit(nullptr), "aclInit");
    check_acl(aclrtSetDevice(0), "aclrtSetDevice");
    const bool hardware = argc == 2 && std::strcmp(argv[1], "--hardware") == 0;
#ifdef asc_stl_lib_test_op_timeout_seconds
    if (hardware) {
        check_acl(aclrtSetOpExecuteTimeOut(asc_stl_lib_test_op_timeout_seconds), "aclrtSetOpExecuteTimeOut");
    }
#endif
    check_acl(aclrtCreateStream(&stream), "aclrtCreateStream");
    check_acl(aclrtMalloc(reinterpret_cast<void**>(&device), sizeof(output), ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc");
    check_acl(
        aclrtMemcpy(device, sizeof(output), output.data(), sizeof(output), ACL_MEMCPY_HOST_TO_DEVICE), "copy input");
    run_checked_kernel(stream, device);
    std::fprintf(stderr, "kernel submitted\n");
    check_acl(
        hardware ? aclrtSynchronizeStreamWithTimeout(stream, 15000) : aclrtSynchronizeStream(stream), "synchronize");
    check_acl(
        aclrtMemcpy(output.data(), sizeof(output), device, sizeof(output), ACL_MEMCPY_DEVICE_TO_HOST), "copy output");
    const bool passed = asc_stl_test::check_lanes(output.data(), stride);
    check_acl(aclrtFree(device), "aclrtFree");
    check_acl(aclrtDestroyStream(stream), "aclrtDestroyStream");
    check_acl(aclrtResetDevice(0), "aclrtResetDevice");
    check_acl(aclFinalize(), "aclFinalize");
    if (passed)
        std::puts("EXPERIMENTAL_KERNEL_PASS");
    return passed ? 0 : 1;
}
