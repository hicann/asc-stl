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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cmath_relation_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cmath_relation_checks_h

#include <asc/std/bit>
#include <asc/std/cmath>

namespace asc_stl_test_cmath {

template <class X, class Y>
CANN_ASC_STL_API unsigned relation_mask(X x, Y y)
{
    namespace s = ::asc::std;
    return s::isgreater(x, y) | (s::isgreaterequal(x, y) << 1) | (s::isless(x, y) << 2) | (s::islessequal(x, y) << 3) |
        (s::islessgreater(x, y) << 4) | (s::isunordered(x, y) << 5);
}

CANN_ASC_STL_API asc_stl_lib_detail_no_inline bool check_relations(unsigned seed)
{
    namespace s = ::asc::std;
    constexpr unsigned greater = 19;
    constexpr unsigned less = 28;
    constexpr unsigned equal = 10;
    constexpr unsigned unordered = 32;
    const auto one = static_cast<float>(seed);
    const auto offset = static_cast<__UINT64_TYPE__>(seed);
    const auto near_one = s::bit_cast<double>(0x3ff0000000000000ULL | (offset << 14));
    const auto negative = s::bit_cast<double>(0xbff0000000000000ULL | (offset << 14));
    const auto nan = s::bit_cast<double>(0x7ff8000000000000ULL | offset);
    const auto tiny = s::bit_cast<float>(seed);
    const auto infinity = s::bit_cast<double>(0x7ff0000000000000ULL);
    const auto largest = s::bit_cast<double>(0x7fefffffffffffffULL);
    const auto two53 = 1ULL << 53;
    // With seed 1, near_one is 1 + 2^-38. A conversion to float loses the difference.
    return relation_mask(one, near_one) == less && relation_mask(near_one, one) == greater &&
        relation_mask(1, near_one) == less && relation_mask(near_one, 1) == greater &&
        relation_mask(1.0, near_one) == less && relation_mask(near_one, near_one) == equal &&
        relation_mask(negative, -one) == less && relation_mask(-0.0F, 0.0) == equal &&
        relation_mask(nan, one) == unordered && relation_mask(near_one, nan) == unordered &&
        relation_mask(largest, infinity) == less && relation_mask(s::bit_cast<double>(offset), 0.0F) == greater &&
        relation_mask(tiny, s::bit_cast<double>(0x36a0000000000000ULL)) == equal &&
        relation_mask(16777216 + static_cast<int>(seed), 16777216.0F) == greater &&
        relation_mask(two53 + offset, two53) == equal && relation_mask(two53 + 3 * offset, two53 + 4) == equal &&
        relation_mask(-1, two53 + offset) == less && relation_mask(~0ULL, 0x1p64) == equal;
}

}  // namespace asc_stl_test_cmath

#endif  // asc_stl_lib_guard_test_cases_asc_std_cmath_relation_checks_h
