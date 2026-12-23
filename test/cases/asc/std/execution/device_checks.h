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

#ifndef asc_stl_lib_guard_test_cases_asc_std_execution_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_execution_device_checks_h

#include <asc/std/execution>
#include <asc/std/type_traits>

namespace asc_stl_test_execution {
namespace ex = asc::std::execution;

CANN_ASC_STL_API int selected(ex::parallel_policy, int value)
{
    return value;
}
CANN_ASC_STL_API int selected(ex::sequenced_policy, int value)
{
    return -value;
}
CANN_ASC_STL_API int check(int seed = 7)
{
    namespace s = asc::std;
    static_assert(s::is_same_v<decltype(ex::par), const ex::parallel_policy>);
    static_assert(s::is_execution_policy_v<ex::parallel_policy> && s::is_execution_policy_v<ex::sequenced_policy>);
    static_assert(!s::is_execution_policy_v<int> && !s::is_execution_policy_v<ex::parallel_policy&> &&
        !s::is_execution_policy_v<const ex::sequenced_policy>);
    static_assert(s::is_same_v<decltype(ex::seq), const ex::sequenced_policy>);
    static_assert(s::is_same_v<decltype(ex::unseq), const ex::unsequenced_policy>);
    static_assert(s::is_same_v<decltype(ex::par_unseq), const ex::parallel_unsequenced_policy>);
    static_assert(s::is_execution_policy<ex::unsequenced_policy>::value &&
        !s::is_execution_policy<const ex::unsequenced_policy>::value);
    static_assert(s::is_execution_policy<ex::parallel_unsequenced_policy>::value &&
        !s::is_execution_policy<ex::parallel_unsequenced_policy&>::value);
    const ex::parallel_policy parallel = ex::par;
    const ex::sequenced_policy serial = ex::seq;
    return selected(parallel, seed) != seed || selected(serial, seed) != -seed;
}
}  // namespace asc_stl_test_execution

#endif  // asc_stl_lib_guard_test_cases_asc_std_execution_device_checks_h
