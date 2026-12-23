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

#ifndef asc_stl_lib_guard_test_cases_asc_std_stack_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_stack_simd_checks_h

#include <asc/std/stack>
#include <asc/std/type_traits>
#include "../../../../support/fixed_sequence.h"

namespace asc_stl_test_stack {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using sequence = asc_stl_test::fixed_sequence<int, 3>;
    using container = s::stack<int, sequence>;
    static_assert(s::is_same_v<container::const_reference, const int&>);
    static_assert(s::is_same_v<container::container_type, sequence>);
    static_assert(s::is_same_v<container::reference, int&>);
    static_assert(s::is_same_v<container::size_type, typename sequence::size_type>);
    static_assert(s::is_same_v<container::value_type, int>);
    container values;
    if (!values.empty())
        return 1;
    values.push(seed);
    values.top() = -seed;
    const container& observed = values;
    return observed.top() == -seed && observed.size() == 1 ? 0 : 2;
}
}  // namespace asc_stl_test_stack

#endif  // asc_stl_lib_guard_test_cases_asc_std_stack_simd_checks_h
