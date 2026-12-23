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

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "launch.h"
#include "vectors.h"
#if defined(asc_stl_lib_test_random_simulation)
#include "../../../../support/simulation_runtime.h"
using random_runtime = asc_stl_test::simulation_runtime;
#else
#include "../../../../support/hardware_runtime.h"
using random_runtime = asc_stl_test::hardware_runtime;
#endif

bool verify(const std::vector<std::uint64_t>& actual, const std::vector<random_vector>& expected)
{
    for (unsigned i = 0; i != expected.size(); ++i) {
        const auto offset = i * random_output_stride;
        const auto& item = expected[i];
        if (actual[offset] != item.first || actual[offset + 1] != item.second || actual[offset + 2] != 0) {
            std::cerr << "Mismatch at seed=" << item.seed << " skip=" << item.skip << " first=" << actual[offset]
                      << " second=" << actual[offset + 1] << " status=" << actual[offset + 2] << '\n';
            return false;
        }
    }
    return true;
}

int main()
{
    std::vector<random_vector> expected;
    std::vector<std::uint64_t> input;
#if defined(asc_stl_lib_test_random_simulation)
    const char* skip = std::getenv("ASC_STL_RANDOM_SKIP");
#endif
    for (const auto& item : random_vectors) {
#if defined(asc_stl_lib_test_random_simulation)
        if (skip != nullptr && std::to_string(item.skip) != skip)
            continue;
#endif
        expected.push_back(item);
        input.push_back(item.seed);
        input.push_back(item.skip);
    }
    const unsigned count = static_cast<unsigned>(expected.size());
    if (count == 0)
        return 2;
    std::vector<std::uint64_t> actual(count * random_output_stride, 0xbadc0ffeeULL);
    const auto input_bytes = input.size() * sizeof(input[0]);
    const auto output_bytes = actual.size() * sizeof(actual[0]);
    random_runtime runtime;
    std::uint64_t* device_input = nullptr;
    std::uint64_t* output = nullptr;
    aclrtStream stream = nullptr;
    bool passed = runtime.initialize(nullptr) == ACL_SUCCESS && runtime.set_device(0) == ACL_SUCCESS &&
        aclrtCreateStream(&stream) == ACL_SUCCESS &&
        aclrtMalloc(reinterpret_cast<void**>(&device_input), input_bytes, ACL_MEM_MALLOC_HUGE_FIRST) == ACL_SUCCESS &&
        aclrtMalloc(reinterpret_cast<void**>(&output), output_bytes, ACL_MEM_MALLOC_HUGE_FIRST) == ACL_SUCCESS;
    if (passed && runtime.ready()) {
        passed = aclrtMemcpy(device_input, input_bytes, input.data(), input_bytes, ACL_MEMCPY_HOST_TO_DEVICE) ==
                ACL_SUCCESS &&
            aclrtMemcpy(output, output_bytes, actual.data(), output_bytes, ACL_MEMCPY_HOST_TO_DEVICE) == ACL_SUCCESS;
    }
    if (passed && runtime.ready()) {
        launch_random(output, device_input, count, stream);
        passed = runtime.synchronize(stream) == ACL_SUCCESS &&
            aclrtMemcpy(actual.data(), output_bytes, output, output_bytes, ACL_MEMCPY_DEVICE_TO_HOST) == ACL_SUCCESS;
        passed = passed && verify(actual, expected);
    }
    if (output)
        passed = runtime.free_device(output) == ACL_SUCCESS && passed;
    if (device_input)
        passed = runtime.free_device(device_input) == ACL_SUCCESS && passed;
    if (stream)
        passed = runtime.destroy_stream(stream) == ACL_SUCCESS && passed;
    passed = runtime.reset_device(0) == ACL_SUCCESS && passed;
    passed = runtime.finalize() == ACL_SUCCESS && passed;
    passed = runtime.finish(passed) == 0;
    if (passed)
        std::cout << "ASC_STL_RANDOM_RUNTIME_PASS comparisons=" << count * 2 << '\n';
    return passed ? 0 : 1;
}
