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

#ifndef asc_stl_lib_guard_test_cases_asc_std_array_runtime_semantics_h
#define asc_stl_lib_guard_test_cases_asc_std_array_runtime_semantics_h

namespace asc_stl_standard_runtime {

enum class test_group {
    calendar,
    algorithms,
    function_objects,
    value_types,
    ranges,
    layouts,
    bytes_and_complex,
    text,
    memory,
    numeric,
    random,
#if defined(asc_stl_lib_test_standard_runtime_simt)
    sequences,
    ordered_set,
    unordered_set,
    unordered_map,
    scoped_allocator,
    adaptors,
    synchronization,
#endif
    count,
};

constexpr int kGroupCount = static_cast<int>(test_group::count);
#if defined(asc_stl_lib_test_standard_runtime_simt)
constexpr int kCoreGroupCount = static_cast<int>(test_group::sequences);
#else
constexpr int kCoreGroupCount = kGroupCount;
#endif

struct test_data {
    int seed;
    int failures[kGroupCount];
#if defined(asc_stl_lib_test_standard_runtime_simt)
    alignas(16) unsigned char container_storage[4096];
    alignas(16) unsigned char synchronization_storage[128];
#endif
};

bool run(test_data& data, int selected);

}  // namespace asc_stl_standard_runtime

#endif  // asc_stl_lib_guard_test_cases_asc_std_array_runtime_semantics_h
