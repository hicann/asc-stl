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

#ifndef asc_stl_lib_guard_experimental_test_support_kernel_driver_support_h
#define asc_stl_lib_guard_experimental_test_support_kernel_driver_support_h

#include <acl/acl.h>
#include <cstdio>
#include <cstdlib>

namespace asc_stl_test {
inline void check_acl(aclError status, const char* operation)
{
    if (status != ACL_SUCCESS) {
        std::fprintf(stderr, "%s failed (%d)\n", operation, static_cast<int>(status));
        std::exit(1);
    }
}

inline bool check_lanes(const unsigned* output, unsigned stride)
{
    bool passed = true;
    for (unsigned i = 0; i < 32; ++i) {
        if (output[i * stride] != i + 1) {
            std::fprintf(stderr, "Mismatch at lane %u: expected %u, got %u\n", i, i + 1, output[i * stride]);
            passed = false;
        }
    }
    return passed;
}
}  // namespace asc_stl_test

#endif  // asc_stl_lib_guard_experimental_test_support_kernel_driver_support_h
