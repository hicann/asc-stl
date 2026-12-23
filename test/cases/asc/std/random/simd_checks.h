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

#ifndef asc_stl_lib_guard_test_cases_asc_std_random_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_random_simd_checks_h

#include <asc/std/random>
#include <asc/std/type_traits>

namespace asc_stl_test_random {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using engine = s::philox4x32;
    static_assert(s::is_same_v<s::linear_congruential_engine<unsigned short, 5, 1, 31>::result_type, unsigned short>);
    static_assert(engine::default_seed == 20111115u);
    static_assert(s::is_same_v<s::uniform_int_distribution<short>::result_type, short>);
    static_assert(s::is_same_v<s::uniform_real_distribution<float>::result_type, float>);
    engine first, explicit_seed(engine::default_seed);
    const auto initial = first();
    if (initial != explicit_seed())
        return 1;
    first.seed();
    if (first() != initial)
        return 2;
    s::uniform_int_distribution<short> fixed(-2, -2);
    s::uniform_real_distribution<float> narrow(-1.0F, 0.0F);
    const float sampled = narrow(first);
    return fixed(first) == -2 && sampled >= -1.0F && sampled < 0.0F ? 0 : 3;
}
}  // namespace asc_stl_test_random

#endif  // asc_stl_lib_guard_test_cases_asc_std_random_simd_checks_h
