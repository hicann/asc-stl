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
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

extern "C" int bench_case_main(int, char**);

// The copied case object still owns its own streams and buffers. Only this
// driver's calls change the single ACL/device lifetime for the process.
extern "C" aclError case_init(const char* file) { return file ? 1 : ACL_SUCCESS; }
extern "C" aclError case_set_device(int32_t id) { return id ? 1 : ACL_SUCCESS; }
extern "C" aclError case_reset_device(int32_t id) { return id ? 1 : ACL_SUCCESS; }
extern "C" aclError case_finalize() { return ACL_SUCCESS; }

using Input = std::pair<std::string, std::string>;

static bool read_matrix(const char* path, std::vector<Input>& inputs) {
    std::ifstream stream(path);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        auto tab = line.find('\t');
        if (tab == std::string::npos || tab == 0 || tab + 1 >= line.size()) return false;
        auto variant = line.substr(0, tab);
        auto size = line.substr(tab + 1);
        if (variant.find_first_of(" \r\n") != std::string::npos ||
            size.find_first_not_of("0123456789") != std::string::npos) return false;
        inputs.emplace_back(std::move(variant), std::move(size));
    }
    return stream.eof() && !inputs.empty();
}

static int verify_matrix(char* program, std::vector<Input>& inputs) {
    int failures = 0;
    for (auto& input : inputs) {
        char* args[] = {program, input.first.data(), input.second.data(), nullptr};
        std::printf("MATRIX_BEGIN %s %s\n", args[1], args[2]);
        std::fflush(stdout);
        int rc = bench_case_main(3, args);
        std::printf("MATRIX_END %s %s %d\n", args[1], args[2], rc);
        std::fflush(stdout);
        if (rc != 0) ++failures;
    }
    return failures ? 1 : 0;
}

static int repeat(int argc, char** argv) {
    for (unsigned i = 0; i < 10; ++i) {
        const char* phase = i < 5 ? "warmup" : "sample";
        const unsigned number = i % 5 + 1;
        std::printf("CASE_BEGIN %s %u\n", phase, number);
        std::fflush(stdout);
        int rc = bench_case_main(argc, argv);
        if (rc) return rc;
        std::printf("CASE_OK %s %u\n", phase, number);
        std::fflush(stdout);
    }
    return 0;
}

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    const bool matrix = std::string(argv[1]) == "--verify-matrix";
    std::vector<Input> inputs;
    if (matrix && !read_matrix(argv[2], inputs)) {
        std::fprintf(stderr, "invalid matrix file %s\n", argv[2]);
        return 2;
    }
    if (setenv("ASC_STL_BENCH_REPEATS", "1", 1) != 0) return 3;
    if (aclInit(nullptr) != ACL_SUCCESS) return 3;
    if (aclrtSetDevice(0) != ACL_SUCCESS) { aclFinalize(); return 3; }
    const int rc = matrix ? verify_matrix(argv[0], inputs) : repeat(argc, argv);
    const aclError reset = aclrtResetDevice(0);
    const aclError finish = aclFinalize();
    return rc ? rc : (reset != ACL_SUCCESS || finish != ACL_SUCCESS);
}
