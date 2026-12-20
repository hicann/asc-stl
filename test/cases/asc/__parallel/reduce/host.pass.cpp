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

#include <asc/__algorithm/frontend.h>

namespace {
bool check_in_place_scans()
{
    int plain[] = {1, 2, 3};
    int transformed[] = {1, 2, 3};
    auto plus = [](int left, int right) { return left + right; };
    auto twice = [](int value) { return 2 * value; };
    asc::detail::scan_operation<int*, int*, int, decltype(plus), asc::detail::identity_operation<int>>{
        plain, plain + 3, plain, 10, plus, {}, false}();
    asc::detail::scan_operation<int*, int*, int, decltype(plus), decltype(twice)>{
        transformed, transformed + 3, transformed, 10, plus, twice, false}();
    return plain[0] == 10 && plain[1] == 11 && plain[2] == 13 && transformed[0] == 10 && transformed[1] == 12 &&
        transformed[2] == 16;
}

bool check_insertion_sort()
{
    int values[] = {3, 1, 2};
    int comparisons = 0;
    auto less = [&comparisons](int left, int right) {
        ++comparisons;
        return left < right;
    };
    asc::detail::insertion_sort_range(values + 3, values + 3, less);
    asc::detail::insertion_sort_range(values, values + 1, less);
    if (comparisons != 0 || values[0] != 3 || values[1] != 1 || values[2] != 2)
        return false;
    asc::detail::insertion_sort_range(values, values + 3, less);
    return values[0] == 1 && values[1] == 2 && values[2] == 3;
}

bool check_radix_keys()
{
    using asc::detail::radix_key_pattern;
    return radix_key_pattern(-1.0F) == 0x407fffffULL && radix_key_pattern(1.0F) == 0xbf800000ULL &&
        radix_key_pattern(-1.0) == 0x400fffffffffffffULL && radix_key_pattern(1.0) == 0xbff0000000000000ULL &&
        radix_key_pattern(static_cast<signed char>(-1)) == 0x7f &&
        radix_key_pattern(static_cast<signed char>(0)) == 0x80;
}

bool check_radix_sort()
{
    constexpr unsigned count = asc::detail::sort_insertion_threshold;
    float input[count]{};
    float scratch[count]{};
    __SIZE_TYPE__ histogram[256]{};
    for (unsigned index = 0; index < count; ++index)
        input[index] = static_cast<float>(count / 2) - static_cast<float>(index);
    auto less = [](float left, float right) { return left < right; };
    asc::detail::radix_sort_operation<float*, decltype(less)>{input, input + count, less, histogram, scratch}();
    for (unsigned index = 0; index < count; ++index) {
        if (input[index] != static_cast<float>(index + 1) - static_cast<float>(count / 2))
            return false;
    }
    return true;
}
}  // namespace

int main()
{
    if (!check_in_place_scans())
        return 4;
    static_assert(__is_trivially_copyable(asc::device_policy));
    if (!check_insertion_sort())
        return 1;
    if (!check_radix_keys())
        return 2;
    return check_radix_sort() ? 0 : 3;
}
