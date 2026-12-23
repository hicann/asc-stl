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

#ifndef asc_stl_lib_guard_test_cases_asc_std_shared_mutex_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_shared_mutex_simd_checks_h

#include <asc/std/shared_mutex>
#include <asc/std/type_traits>

namespace asc_stl_test_shared_mutex {
struct mutex {
    CANN_ASC_STL_API void unlock_shared()
    {}
};
}  // namespace asc_stl_test_shared_mutex
namespace asc_stl_test_shared_mutex {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using lock = s::shared_lock<mutex>;
    static_assert(s::is_same_v<lock::mutex_type, mutex>);
    mutex m;
    lock empty, deferred(m, s::defer_lock);
    return empty.mutex() == nullptr && deferred.mutex() == &m && !deferred.owns_lock() ? 0 : 1;
}
}  // namespace asc_stl_test_shared_mutex

#endif  // asc_stl_lib_guard_test_cases_asc_std_shared_mutex_simd_checks_h
