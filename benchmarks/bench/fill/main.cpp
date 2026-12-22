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
#include <acl/acl.h>
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <vector>

template <class T>
void launch_fill(T*, unsigned, void*);

void check(aclError result, const char* action)
{
    if (result != ACL_SUCCESS) {
        std::fprintf(stderr, "%s failed (ACL %d)\n", action, static_cast<int>(result));
        std::exit(EXIT_FAILURE);
    }
}

template <class T>
bool run(unsigned elements)
{
    void* device = nullptr;
    aclrtStream stream{};
    check(aclrtCreateStream(&stream), "create stream");
    const size_t bytes = size_t(elements) * sizeof(T);
    check(aclrtMalloc(&device, bytes, ACL_MEM_MALLOC_HUGE_FIRST), "allocate output");
    check(aclrtMemset(device, bytes, 0, bytes), "clear output");
    launch_fill(static_cast<T*>(device), elements, stream);
    check(aclrtSynchronizeStream(stream), "synchronize fill");

    // Read back in chunks to bound host memory for large inputs.
    std::vector<T> host(std::min<size_t>(elements, 1u << 20));
    bool valid = true;
    for (size_t first = 0; first < elements; first += host.size()) {
        const size_t count = std::min(host.size(), size_t(elements) - first);
        check(aclrtMemcpy(host.data(), host.size() * sizeof(T), static_cast<T*>(device) + first,
                          count * sizeof(T), ACL_MEMCPY_DEVICE_TO_HOST), "read fill output");
        auto bad = std::find_if(host.begin(), host.begin() + count, [](T value) { return value != T{42}; });
        if (bad != host.begin() + count) {
            std::fprintf(stderr, "unexpected value at element %zu\n", first + size_t(bad - host.begin()));
            valid = false;
            break;
        }
    }
    check(aclrtFree(device), "free output");
    check(aclrtDestroyStream(stream), "destroy stream");
    return valid;
}

int main(int argc, char** argv)
{
    using Runner = bool (*)(unsigned);
    struct Case { std::string_view name; Runner run; };
    constexpr Case cases[] = {{"i8", run<int8_t>}, {"i16", run<int16_t>}, {"i32", run<int32_t>},
                              {"i64", run<int64_t>}, {"f32", run<float>}, {"f64", run<double>}};
    unsigned elements = 0;
    if (argc == 3) {
        std::string_view n(argv[2]);
        auto parsed = std::from_chars(n.data(), n.data() + n.size(), elements);
        if (parsed.ec == std::errc{} && parsed.ptr == n.data() + n.size() && elements && elements <= (1u << 28)) {
            for (const auto& entry : cases) {
                if (entry.name != argv[1]) continue;
                check(aclInit(nullptr), "initialize ACL");
                check(aclrtSetDevice(0), "select device 0");
                const bool ok = entry.run(elements);
                check(aclrtResetDevice(0), "reset device");
                check(aclFinalize(), "finalize ACL");
                if (ok) std::printf("PASS %s %u\n", argv[1], elements);
                return ok ? EXIT_SUCCESS : EXIT_FAILURE;
            }
        }
    }
    std::fprintf(stderr, "usage: %s {i8|i16|i32|i64|f32|f64} elements (1..268435456)\n", argv[0]);
    return 2;
}
