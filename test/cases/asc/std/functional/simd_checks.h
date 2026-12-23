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

#ifndef asc_stl_lib_guard_test_cases_asc_std_functional_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_functional_simd_checks_h

#include <asc/std/functional>
#include <asc/std/bit>

namespace asc_stl_test_functional {
enum class code : unsigned { zero, one };
struct bytes {
    unsigned char data[4];
};
template <class T>
CANN_ASC_STL_API bool integral_hash(T input)
{
    return asc::std::hash<T>{}(input) == static_cast<asc::std::size_t>(input);
}

CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    const auto a = s::hash<int>{}(-seed);
    const auto b = s::hash<int>{}(-seed);
    int values[2]{};
    int* p = values;
    if (!integral_hash(char{0}) || !integral_hash(static_cast<signed char>(-1)) ||
        !integral_hash(static_cast<unsigned char>(255)) || !integral_hash(wchar_t{0}) || !integral_hash(char16_t{0}) ||
        !integral_hash(char32_t{0}) || !integral_hash(short{-1}) || !integral_hash(static_cast<unsigned short>(0)) ||
        !integral_hash(-seed) || !integral_hash(~0U) || !integral_hash(-1L) || !integral_hash(0UL) ||
        !integral_hash(-1LL) || !integral_hash(0ULL))
        return 1;
    const bytes left{{0, 255, 0, 255}}, right{{0, 255, 0, 255}};
    const auto negative_zero = s::bit_cast<double>(static_cast<__UINT64_TYPE__>(1) << 63);
    if (s::hash<code>{}(code::one) != s::hash<unsigned>{}(1u) || s::hash<bytes>{}(left) != s::hash<bytes>{}(right) ||
        s::hash<float>{}(-0.0F) != s::hash<float>{}(0.0F) || s::hash<double>{}(negative_zero) != s::hash<double>{}(0.0))
        return 2;
    const auto null_hash = s::hash<int*>{}(nullptr);
    return a == b && s::hash<bool>{}(false) == s::hash<bool>{}(false) &&
            s::hash<int*>{}(p) == s::hash<int*>{}(values) && null_hash == s::hash<int*>{}(nullptr) ?
        0 :
        1;
}
}  // namespace asc_stl_test_functional

#endif  // asc_stl_lib_guard_test_cases_asc_std_functional_simd_checks_h
