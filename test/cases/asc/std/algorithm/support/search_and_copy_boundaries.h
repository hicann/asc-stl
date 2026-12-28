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

#ifndef asc_stl_lib_guard_test_cases_asc_std_algorithm_support_search_and_copy_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_algorithm_support_search_and_copy_boundaries_h

#include <asc/std/algorithm>

namespace asc_stl_test_algorithm::search_and_copy_boundaries {
namespace s = asc::std;

asc_stl_lib_api int searches(int base)
{
    const int values[] = {base, base + 1, base + 2};
    int calls = 0;
    const auto same = [&calls](int left, int right) {
        ++calls;
        return left == right;
    };
    if (s::adjacent_find(values, values + 3) != values + 3 || s::adjacent_find(values, values, same) != values ||
        calls != 0)
        return 4;

    if (s::count(values, values + 3, base + 3) != 0)
        return 13;
    const auto missing = [base, &calls](int item) {
        ++calls;
        return item == base + 3;
    };
    if (s::count_if(values, values + 3, missing) != 0 || calls != 3)
        return 14;
    if (s::find(values, values, base) != values)
        return 19;

    const int absent[] = {base + 1, base};
    if (s::find_end(values, values + 3, absent, absent + 2) != values + 3 ||
        s::find_end(values, values + 1, values, values + 2, same) != values + 1)
        return 20;

    calls = 0;
    if (s::find_first_of(values, values + 3, absent, absent, same) != values + 3 ||
        s::find_first_of(values, values, absent, absent + 2, same) != values || calls != 0)
        return 21;
    if (s::find_if(values, values + 3, missing) != values + 3 || s::find_if(values, values, missing) != values ||
        calls != 3)
        return 22;
    return 0;
}

struct count_visits {
    int calls = 0;
    asc_stl_lib_api void operator()([[maybe_unused]] int value)
    {
        ++calls;
    }
};

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_empty_generation(int (&dest)[3])
{
    int generated = 0;
    const auto next = [&generated]() { return ++generated; };
    if (s::generate_n(dest + 1, -2, next) != dest + 1 || generated != 0 || dest[0] != -41 || dest[1] != -42 ||
        dest[2] != -43)
        return 27;
    s::iter_swap(dest + 1, dest + 1);
    if (dest[0] != -41 || dest[1] != -42 || dest[2] != -43)
        return 36;
    return 0;
}

asc_stl_lib_api int writes(int base)
{
    const int source[] = {base, base + 1, base + 2};
    int dest[] = {-41, -42, -43};
    if (s::copy_backward(source, source, dest + 2) != dest + 2 || dest[0] != -41 || dest[1] != -42 || dest[2] != -43)
        return 10;

    int calls = 0;
    const auto reject = [base, &calls](int item) {
        ++calls;
        return item > base + 2;
    };
    if (s::copy_if(source, source + 3, dest + 1, reject) != dest + 1 ||
        s::copy_if(source, source, dest + 1, reject) != dest + 1 || calls != 3 || dest[0] != -41 || dest[1] != -42 ||
        dest[2] != -43)
        return 11;

    s::fill(dest + 1, dest + 1, base);
    if (dest[0] != -41 || dest[1] != -42 || dest[2] != -43)
        return 17;
    const auto visited = s::for_each(source + 1, source + 1, count_visits{});
    if (visited.calls != 0)
        return 24;
    return check_empty_generation(dest);
}

asc_stl_lib_api int comparisons(int base)
{
    const int low = base;
    const int high = base + 2;
    const int low_value = low;
    const int high_value = high;
    if (&s::clamp(low_value, low, high) != &low_value || &s::clamp(high_value, low, high) != &high_value ||
        &s::clamp(low_value, low, low) != &low_value)
        return 8;

    const int left[] = {base, base, base + 1};
    const int right[] = {base, base + 1, base + 1};
    const int changed_last[] = {base, base, base + 2};
    int compared = 0;
    const auto same = [&compared](int a, int b) {
        ++compared;
        return a == b;
    };
    if (!s::equal(left, left, right, right, same) || compared != 0 ||
        s::equal(left, left + 3, changed_last, changed_last + 3))
        return 15;
    if (!s::includes(left, left + 3, right, right) || s::includes(left, left + 3, right, right + 3))
        return 28;
    if (!s::is_permutation(left, left, right, right) || s::is_permutation(left, left + 3, right, right + 3))
        return 33;
    if (s::lexicographical_compare(left, left, right, right) ||
        !s::lexicographical_compare(left, left, right, right + 1) ||
        s::lexicographical_compare(right, right + 1, left, left) ||
        s::lexicographical_compare(left, left + 3, left, left + 3))
        return 37;
    return 0;
}

asc_stl_lib_api int check_sorted_boundaries(int base)
{
    const int up[] = {base, base, base + 1};
    if (!s::is_sorted(up, up) || !s::is_sorted(up, up + 1) || !s::is_sorted(up, up + 3))
        return 34;
    if (s::is_sorted_until(up, up + 3) != up + 3)
        return 35;
#if !asc_stl_lib_detail_simt_compilation()
    int merged[] = {-71, base, base + 1, -72};
    s::inplace_merge(merged + 1, merged + 1, merged + 3);
    if (merged[0] != -71 || merged[1] != base || merged[2] != base + 1 || merged[3] != -72)
        return 29;
    s::inplace_merge(merged + 1, merged + 3, merged + 3);
    if (merged[0] != -71 || merged[1] != base || merged[2] != base + 1 || merged[3] != -72)
        return 29;
#endif
    return 0;
}

asc_stl_lib_api int ordered_ranges(int base)
{
    const int down[] = {base + 2, base + 1, base + 1, base};
    const auto greater = [](int a, int b) { return a > b; };
    const auto empty = s::equal_range(down, down, base);
    const auto before = s::equal_range(down, down + 4, base + 3, greater);
    const auto after = s::equal_range(down, down + 4, base - 1, greater);
    if (empty.first != down || empty.second != down || before.first != down || before.second != down ||
        after.first != down + 4 || after.second != down + 4)
        return 16;
    if (!s::is_heap(down, down) || !s::is_heap(down, down + 1) || s::is_heap(down, down + 2, greater))
        return 30;
    if (s::is_heap_until(down, down) != down || s::is_heap_until(down, down + 1) != down + 1)
        return 31;

    return check_sorted_boundaries(base);
}

asc_stl_lib_api int check(int seed)
{
    const int base = seed % 16;
    if (const int failure = searches(base))
        return failure;
    if (const int failure = writes(base))
        return failure;
    if (const int failure = comparisons(base))
        return failure;
    return ordered_ranges(base);
}
}  // namespace asc_stl_test_algorithm::search_and_copy_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_algorithm_support_search_and_copy_boundaries_h
