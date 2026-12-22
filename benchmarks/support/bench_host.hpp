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
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <limits>

#include <acl/acl.h>

namespace bench {
inline void checked(int code, const char* op) {
    if (code) {
        std::fprintf(stderr, "%s failed (%d)\n", op, code);
        std::exit(EXIT_FAILURE);
    }
}

class Session {
public:
    Session() {
        checked(aclInit(nullptr), "aclInit");
        checked(aclrtSetDevice(0), "aclrtSetDevice");
        checked(aclrtCreateStream(&stream_), "create ACL stream");
    }
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    ~Session() {
        checked(aclrtDestroyStream(stream_), "destroy ACL stream");
        checked(aclrtResetDevice(0), "reset NPU");
        checked(aclFinalize(), "aclFinalize");
    }
    void* stream() const { return stream_; }
    void sync() const {
        checked(aclrtSynchronizeStream(stream_), "NPU synchronize");
    }
    template <class F>
    void measure(F run) const {
        const char* value = std::getenv("ASC_STL_BENCH_REPEATS");
        const int repetitions = value ? std::atoi(value) : 1;
        if (repetitions < 1 || repetitions > 100) throw std::invalid_argument("invalid repeat count");
        for (int i = 0; i < repetitions; ++i) { run(); sync(); }
    }
    template <class F>
    void measure_once(F run) const {
        run();
        sync();
    }
private:
    aclrtStream stream_{};
};

template <class T>
class Buffer {
public:
    explicit Buffer(size_t count) : count_(count) {
        if (count == 0 || count > std::numeric_limits<size_t>::max()/sizeof(T))
            throw std::length_error("invalid device buffer size");
        checked(aclrtMalloc(reinterpret_cast<void**>(&ptr_), count * sizeof(T), ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc");
    }
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    ~Buffer() {
        checked(aclrtFree(ptr_), "aclrtFree");
    }
    T* get() const { return ptr_; }
    void upload(const T* host, size_t n) const {
        check_count(n);
        checked(aclrtMemcpy(ptr_, n*sizeof(T), host, n*sizeof(T), ACL_MEMCPY_HOST_TO_DEVICE), "upload");
    }
    void download(T* host, size_t n) const {
        check_count(n);
        checked(aclrtMemcpy(host, n*sizeof(T), ptr_, n*sizeof(T), ACL_MEMCPY_DEVICE_TO_HOST), "download");
    }
private:
    void check_count(size_t n) const {
        if(n > count_) throw std::length_error("copy exceeds device allocation");
    }
    T* ptr_{};
    size_t count_;
};
}  // namespace bench
