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

#ifndef asc_stl_lib_guard_test_cases_asc_std_numeric_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_numeric_device_checks_h

#include <asc/std/numeric>
#include <asc/std/limits>

namespace asc_stl_test_numeric {
struct add {
    asc_stl_lib_api int operator()(int a, int b) const
    {
        return a + b;
    }
};
struct multiply {
    asc_stl_lib_api int operator()(int a, int b) const
    {
        return a * b;
    }
};
struct twice {
    asc_stl_lib_api int operator()(int a) const
    {
        return a * 2;
    }
};

enum class expected_sequence { sum, differences, neighboring_sum, previous_sum };

asc_stl_lib_api int expected_element(expected_sequence sequence, int index)
{
    if (sequence == expected_sequence::sum)
        return index * (index + 1);
    if (sequence == expected_sequence::previous_sum)
        return index * (index - 1);
    if (sequence == expected_sequence::differences)
        return index ? 2 : 0;
    return index ? 4 * index - 2 : 0;
}

asc_stl_lib_api int check_iota(int seed, int* a)
{
    a[0] = 91;
    a[5] = 96;
    ::asc::std::iota(a + 1, a + 5, seed - 9);
    if (a[0] != 91 || a[1] != -2 || a[2] != -1 || a[3] != 0 || a[4] != 1 || a[5] != 96)
        return 1;
    ::asc::std::iota(a, a, -17);
    if (a[0] != 91 || ::asc::std::accumulate(a, a, -7) != -7 || ::asc::std::accumulate(a, a, -7, multiply{}) != -7 ||
        ::asc::std::inner_product(a, a, a, -7) != -7 ||
        ::asc::std::inner_product(a, a, a, -7, add{}, multiply{}) != -7 || ::asc::std::reduce(a, a) != 0 ||
        ::asc::std::reduce(a, a, -7) != -7 || ::asc::std::reduce(a, a, -7, multiply{}) != -7 ||
        ::asc::std::transform_reduce(a, a, a, -7) != -7 ||
        ::asc::std::transform_reduce(a, a, a, -7, add{}, multiply{}) != -7 ||
        ::asc::std::transform_reduce(a, a, -7, add{}, twice{}) != -7)
        return 8;
    return 0;
}

asc_stl_lib_api int check_reductions(int* a, int* b)
{
    if (::asc::std::accumulate(a + 1, a + 5, 5) != 3 || ::asc::std::accumulate(b + 1, b + 4, 1, multiply{}) != 48 ||
        ::asc::std::inner_product(a + 1, a + 5, b, 3) != 7 ||
        ::asc::std::inner_product(a + 1, a + 5, b, 3, add{}, add{}) != 13)
        return 2;
    if (::asc::std::reduce(a + 1, a + 5) != -2 || ::asc::std::reduce(a + 1, a + 5, 5) != 3 ||
        ::asc::std::reduce(b + 1, b + 4, 1, multiply{}) != 48 ||
        ::asc::std::transform_reduce(a + 1, a + 5, b, 3) != 7 ||
        ::asc::std::transform_reduce(a + 1, a + 5, b, 3, add{}, add{}) != 13 ||
        ::asc::std::transform_reduce(a + 1, a + 5, 3, add{}, twice{}) != -1)
        return 3;
    return 0;
}

asc_stl_lib_api int check_scans(int* b)
{
    for (int n = 0; n <= 4; ++n) {
        int* out = b + 4;
        for (int i = 0; i < 5; ++i)
            out[i] = 111;
        auto verify = [&](int* result, expected_sequence oracle, int scale, int offset) {
            if (result != out + n || out[n] != 111)
                return false;
            for (int i = 0; i < n; ++i) {
                if (out[i] != expected_element(oracle, i) * scale + offset)
                    return false;
                out[i] = 111;
            }
            return true;
        };
        if (!verify(::asc::std::adjacent_difference(b, b + n, out), expected_sequence::differences, 1, 0) ||
            !verify(::asc::std::adjacent_difference(b, b + n, out, add{}), expected_sequence::neighboring_sum, 1, 0) ||
            !verify(::asc::std::partial_sum(b, b + n, out), expected_sequence::sum, 1, 0) ||
            !verify(::asc::std::partial_sum(b, b + n, out, add{}), expected_sequence::sum, 1, 0))
            return 4;
        if (!verify(::asc::std::exclusive_scan(b, b + n, out, 3), expected_sequence::previous_sum, 1, 3) ||
            !verify(::asc::std::exclusive_scan(b, b + n, out, 3, add{}), expected_sequence::previous_sum, 1, 3) ||
            !verify(::asc::std::inclusive_scan(b, b + n, out), expected_sequence::sum, 1, 0) ||
            !verify(::asc::std::inclusive_scan(b, b + n, out, add{}), expected_sequence::sum, 1, 0) ||
            !verify(::asc::std::inclusive_scan(b, b + n, out, add{}, 3), expected_sequence::sum, 1, 3) ||
            !verify(::asc::std::transform_exclusive_scan(b, b + n, out, 3, add{}, twice{}),
                expected_sequence::previous_sum, 2, 3) ||
            !verify(
                ::asc::std::transform_inclusive_scan(b, b + n, out, add{}, twice{}), expected_sequence::sum, 2, 0) ||
            !verify(
                ::asc::std::transform_inclusive_scan(b, b + n, out, add{}, twice{}, 3), expected_sequence::sum, 2, 3))
            return 5;
    }
    return 0;
}

asc_stl_lib_api int check_midpoints(int* b, int lo, int hi)
{
    if (::asc::std::midpoint(lo, hi) != -1 || ::asc::std::midpoint(hi, lo) != 0 ||
        ::asc::std::midpoint(b, b + 3) != b + 1 || ::asc::std::midpoint(b + 3, b) != b + 2 ||
        ::asc::std::midpoint(-4.0F, 2.0F) != -1.0F || ::asc::std::gcd(-12, 18) != 6 || ::asc::std::gcd(0, 0) != 0 ||
        ::asc::std::lcm(-12, 18) != 36 || ::asc::std::lcm(0, -12) != 0 || ::asc::std::gcd(lo, 1LL) != 1 ||
        ::asc::std::lcm(0LL, lo) != 0)
        return 6;
    return 0;
}

asc_stl_lib_api int check_values(int seed, int* a)
{
    if (const int failure = check_iota(seed, a))
        return failure;
    int* b = a + 6;
    for (int i = 0; i < 4; ++i)
        b[i] = i * 2;
    if (const int failure = check_reductions(a, b))
        return failure;

    if (const int failure = check_scans(b))
        return failure;
    const int lo = ::asc::std::numeric_limits<int>::min();
    const int hi = ::asc::std::numeric_limits<int>::max();
    if (const int failure = check_midpoints(b, lo, hi))
        return failure;
    if (::asc::std::saturating_add(hi, 1) != hi || ::asc::std::saturating_sub(lo, 1) != lo ||
        ::asc::std::saturating_mul(lo, -2) != hi || ::asc::std::saturating_div(lo, -1) != hi ||
        ::asc::std::saturating_cast<unsigned char>(-1) != 0 || ::asc::std::saturating_cast<signed char>(500) != 127)
        return 7;
    if (::asc::std::saturating_add(lo, -1) != lo || ::asc::std::saturating_sub(hi, -1) != hi ||
        ::asc::std::saturating_mul(hi, -2) != lo || ::asc::std::saturating_div(-7, 2) != -3 ||
        ::asc::std::saturating_cast<signed char>(-129) != -128)
        return 9;
    return 0;
}
asc_stl_lib_api int check(int seed, void* workspace)
{
    return check_values(seed, static_cast<int*>(workspace));
}
}  // namespace asc_stl_test_numeric

#endif  // asc_stl_lib_guard_test_cases_asc_std_numeric_device_checks_h
