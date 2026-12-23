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
#include <cstdint>
#include <iostream>
#include "../../../../../../support/hardware_runtime.h"
#include "launch.h"

namespace {

constexpr int kDeviceId = 0;
constexpr std::size_t kResultCount = 8;

bool check(aclError result, const char* operation)
{
    if (result == ACL_SUCCESS) {
        return true;
    }
    std::cerr << operation << " failed with ACL error " << result << '\n';
    return false;
}

}  // namespace

#if defined(asc_stl_lib_test_source_location_simd)

#else

#endif

int main()
{
    asc_stl_test::hardware_runtime runtime;
    const std::array<std::uint32_t, kResultCount> expected = {
        0x13579BDFU, 321U, 27U, 654U, 23U, 24U, 0x2468ACE0U, 0x55AA55AAU};
    std::array<std::uint32_t, kResultCount> actual{};
    std::uint32_t* device_output = nullptr;
    aclrtStream stream = nullptr;

    bool passed = check(runtime.initialize(nullptr), "aclInit") &&
        check(runtime.set_device(kDeviceId), "aclrtSetDevice") &&
        check(aclrtCreateStream(&stream), "aclrtCreateStream") &&
        check(aclrtMalloc(reinterpret_cast<void**>(&device_output), sizeof(actual), ACL_MEM_MALLOC_HUGE_FIRST),
            "aclrtMalloc");
    if (passed && runtime.ready()) {
#if defined(asc_stl_lib_test_source_location_simd)
        launch_asc_stl_source_location_simd(device_output, stream);
#else
        launch_asc_stl_source_location_simt(device_output, stream);
#endif
        passed = check(runtime.synchronize(stream), "aclrtSynchronizeStream") &&
            check(aclrtMemcpy(actual.data(), sizeof(actual), device_output, sizeof(actual), ACL_MEMCPY_DEVICE_TO_HOST),
                "aclrtMemcpy") &&
            actual == expected;
    }

    if (actual != expected) {
        for (std::size_t index = 0; index < actual.size(); ++index) {
            std::cerr << "result[" << index << "]=" << actual[index] << " expected=" << expected[index] << '\n';
        }
    }
    if (device_output != nullptr) {
        passed = check(runtime.free_device(device_output), "aclrtFree") && passed;
    }
    if (stream != nullptr) {
        passed = check(runtime.destroy_stream(stream), "aclrtDestroyStream") && passed;
    }
    passed = check(runtime.reset_device(kDeviceId), "aclrtResetDevice") && passed;
    passed = check(runtime.finalize(), "aclFinalize") && passed;

    passed = runtime.finish(passed) == 0;
    std::cout << (passed ? "PASS" : "FAIL") << ": source_location "
#if defined(asc_stl_lib_test_source_location_simd)
              << "D-SIMD"
#else
              << "D-SIMT"
#endif
              << " hardware sentinel=0x55AA55AA\n";
    return passed ? 0 : 1;
}
