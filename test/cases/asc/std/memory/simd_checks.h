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

#ifndef asc_stl_lib_guard_test_cases_asc_std_memory_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_memory_simd_checks_h

#include <asc/std/memory>

namespace asc_stl_test_memory {
struct generous {
    using value_type = int;
    int* storage;
    CANN_ASC_STL_API asc::std::allocation_result<int*> allocate_at_least(asc::std::size_t n)
    {
        return {storage, n + 1};
    }
};
struct fallback {
    using value_type = int;
    int* storage;
    CANN_ASC_STL_API int* allocate(asc::std::size_t)
    {
        return storage;
    }
};
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    int space[4] = {};
    generous a{space};
    fallback b{space};
    const auto zero = s::allocate_at_least(a, 0);
    const auto expanded = s::allocate_at_least(a, 2);
    const auto exact = s::allocate_at_least(b, 1);
    if (zero.ptr != space || zero.count != 1 || expanded.ptr != space || expanded.count != 3 || exact.ptr != space ||
        exact.count != 1)
        return 1;
    exact.ptr[0] = seed;
    return space[0] == seed ? 0 : 2;
}
}  // namespace asc_stl_test_memory

#endif  // asc_stl_lib_guard_test_cases_asc_std_memory_simd_checks_h
