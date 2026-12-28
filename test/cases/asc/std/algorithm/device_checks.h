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

#ifndef asc_stl_lib_guard_test_cases_asc_std_algorithm_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_algorithm_device_checks_h

#include <asc/__detail/attributes.h>
#include <asc/std/algorithm>
#include <asc/std/random>
#include "support/classic_device_checks.h"
#include "support/private_sort.h"
#include "support/search_and_copy_boundaries.h"
#include "support/ordering_boundaries.h"
#include "support/v1_algorithm_semantics.h"

namespace asc_stl_test_algorithm {
struct less {
    asc_stl_lib_api bool operator()(int a, int b) const
    {
        return a < b;
    }
};
struct even {
    asc_stl_lib_api bool operator()(int a) const
    {
        return a % 2 == 0;
    }
};
struct add {
    asc_stl_lib_api int operator()(int a, int b) const
    {
        return a + b;
    }
};

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_lookup_and_sort(int (&edge)[3], int seed)
{
    namespace r = ::asc::std::ranges;
    if (r::find(edge, edge, seed) != edge || r::find(edge, seed) != edge || r::find(edge, seed + 5) != edge + 3)
        return 8;
    if (r::contains(edge, edge, seed) || !r::contains(edge, -2) || r::contains(edge, seed + 5))
        return 9;
    if (r::sort(edge, edge) != edge || r::sort(edge) != edge + 3 || edge[0] != -2 || edge[1] != seed || edge[2] != seed)
        return 10;
    if (r::fold_left(edge, edge, 13, add{}) != 13 || r::fold_left(edge, 0, add{}) != 2 * seed - 2)
        return 11;
    return 0;
}

template <class NeverType, class AlwaysType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_empty_range_copies(
    int (&edge)[3], int& untouched, const NeverType& never, const AlwaysType& always)
{
    namespace r = ::asc::std::ranges;
    const auto empty_copy = r::copy(edge, edge, &untouched);
    const auto none_kept = r::copy_if(edge, &untouched, never);
    const auto all_removed = r::remove_copy_if(edge, &untouched, always);
    if (empty_copy.in != edge || empty_copy.out != &untouched || none_kept.in != edge + 3 ||
        none_kept.out != &untouched || all_removed.in != edge + 3 || all_removed.out != &untouched ||
        r::fill(&untouched, &untouched, 0) != &untouched || untouched != -99)
        return 12;
    return 0;
}

template <class AlwaysType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_short_range_outputs(
    int (&edge)[3], int& untouched, const AlwaysType& always)
{
    namespace r = ::asc::std::ranges;
    int single[] = {1}, binary_out[] = {-99, -99};
    r::binary_transform_result<int*, int*, int*> shorter = r::transform(edge, single, binary_out, add{});
    if (shorter.in1 != edge + 1 || shorter.in2 != single + 1 || shorter.out != binary_out + 1 || binary_out[0] != -1 ||
        binary_out[1] != -99)
        return 13;
    const auto same_end = r::partition_copy(edge, edge, &untouched, binary_out, always);
    if (same_end.in != edge || same_end.out1 != &untouched || same_end.out2 != binary_out || untouched != -99)
        return 14;
    const auto removed = r::remove_if(edge, always);
    if (removed.begin() != edge || removed.end() != edge + 3)
        return 15;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_copy_and_fill(
    const int (&input)[4], int (&out)[5], int seed)
{
    namespace r = ::asc::std::ranges;
    r::copy_result<const int*, int*> copy = r::copy(input, out);
    if (copy.in != input + 4 || copy.out != out + 4 || out[0] != seed || out[1] != seed + 1 || out[2] != seed ||
        out[3] != seed + 3 || out[4] != -51)
        return 1;
    if (r::fill(out, out + 4, -52) != out + 4 || out[0] != -52 || out[1] != -52 || out[2] != -52 || out[3] != -52 ||
        out[4] != -51)
        return 2;
    return 0;
}

template <class IsSeedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_filtered_copies(
    const int (&input)[4], int (&out)[5], const IsSeedType& is_seed, int seed)
{
    namespace r = ::asc::std::ranges;
    r::copy_if_result<const int*, int*> kept = r::copy_if(input, out, is_seed);
    if (kept.in != input + 4 || kept.out != out + 2 || out[0] != seed || out[1] != seed || out[2] != -52)
        return 3;
    r::remove_copy_if_result<const int*, int*> skipped = r::remove_copy_if(input, out, is_seed);
    if (skipped.in != input + 4 || skipped.out != out + 2 || out[0] != seed + 1 || out[1] != seed + 3 || out[2] != -52)
        return 4;
    return 0;
}

template <class IsSeedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_partition_outputs(
    const int (&input)[4], int (&out)[5], const IsSeedType& is_seed, int seed)
{
    namespace r = ::asc::std::ranges;
    int yes[] = {0, 0, -53};
    out[0] = -52;
    r::partition_copy_result<const int*, int*, int*> split = r::partition_copy(input, yes, out, is_seed);
    if (split.in != input + 4 || split.out1 != yes + 2 || split.out2 != out + 2 || yes[0] != seed || yes[1] != seed ||
        yes[2] != -53 || out[0] != seed + 1 || out[1] != seed + 3 || out[2] != -52)
        return 5;
    int mixed[] = {seed, seed + 1, seed, seed + 3};
    const auto tail = r::remove_if(mixed, is_seed);
    if (tail.begin() != mixed + 2 || tail.end() != mixed + 4 || mixed[0] != seed + 1 || mixed[1] != seed + 3)
        return 6;
    return 0;
}

// Isolate lane-private scratch space. Inline the helpers that borrow these arrays.
asc_stl_lib_api asc_stl_lib_detail_no_inline int range_writes(int seed)
{
    namespace r = ::asc::std::ranges;
    int edge[] = {seed, -2, seed};
    int untouched = -99;
    const auto never = [](int) { return false; };
    const auto always = [](int) { return true; };
    if (const int failure = check_range_lookup_and_sort(edge, seed))
        return failure;
    if (const int failure = check_empty_range_copies(edge, untouched, never, always))
        return failure;
    if (const int failure = check_short_range_outputs(edge, untouched, always))
        return failure;
    const int input[] = {seed, seed + 1, seed, seed + 3};
    int out[] = {0, 0, 0, 0, -51};
    if (const int failure = check_range_copy_and_fill(input, out, seed))
        return failure;
    const auto is_seed = [seed](int x) { return x == seed; };
    if (const int failure = check_range_filtered_copies(input, out, is_seed, seed))
        return failure;
    if (const int failure = check_range_partition_outputs(input, out, is_seed, seed))
        return failure;
    r::unary_transform_result<const int*, int*> transformed = r::transform(input, out, [](int x) { return x + 4; });
    if (transformed.in != input + 4 || transformed.out != out + 4 || out[0] != seed + 4 || out[1] != seed + 5 ||
        out[2] != seed + 4 || out[3] != seed + 7 || out[4] != -51)
        return 7;
    return 0;
}

struct token {
    int value;
    asc_stl_lib_api operator int() const&
    {
        return value;
    }
    asc_stl_lib_api operator int() &&
    {
        return -value;
    }
};

asc_stl_lib_api int check_binary_results(int seed)
{
    namespace r = ::asc::std::ranges;
    const r::in_fun_result<token, token> in_fun{{seed}, {seed + 1}};
    r::for_each_result<int, int> copied_fun = in_fun;
    r::for_each_n_result<int, int> moved_fun = r::in_fun_result<token, token>{{seed}, {seed + 1}};
    if (copied_fun.in != seed || copied_fun.fun != seed + 1 || moved_fun.in != -seed || moved_fun.fun != -seed - 1)
        return 1;
    const r::in_out_result<token, token> out{{seed}, {seed + 1}};
    r::in_out_result<int, int> copied_out = out;
    r::in_out_result<int, int> moved_out = r::in_out_result<token, token>{{seed}, {seed + 1}};
    if (copied_out.in != seed || copied_out.out != seed + 1 || moved_out.in != -seed || moved_out.out != -seed - 1)
        return 2;
    return 0;
}

asc_stl_lib_api int check_ternary_results(int seed)
{
    namespace r = ::asc::std::ranges;
    const r::in_in_out_result<token, token, token> in_in_out{{seed}, {seed + 1}, {seed + 2}};
    r::in_in_out_result<int, int, int> copied_in_in_out = in_in_out;
    r::in_in_out_result<int, int, int> moved_in_in_out =
        r::in_in_out_result<token, token, token>{{seed}, {seed + 1}, {seed + 2}};
    if (copied_in_in_out.in1 != seed || copied_in_in_out.in2 != seed + 1 || copied_in_in_out.out != seed + 2 ||
        moved_in_in_out.in1 != -seed || moved_in_in_out.in2 != -seed - 1 || moved_in_in_out.out != -seed - 2)
        return 3;
    const r::in_out_out_result<token, token, token> in_out_out{{seed}, {seed + 1}, {seed + 2}};
    r::in_out_out_result<int, int, int> copied_in_out_out = in_out_out;
    r::in_out_out_result<int, int, int> moved_in_out_out =
        r::in_out_out_result<token, token, token>{{seed}, {seed + 1}, {seed + 2}};
    if (copied_in_out_out.in != seed || copied_in_out_out.out1 != seed + 1 || copied_in_out_out.out2 != seed + 2 ||
        moved_in_out_out.in != -seed || moved_in_out_out.out1 != -seed - 1 || moved_in_out_out.out2 != -seed - 2)
        return 4;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int range_results(int seed)
{
    if (const int failure = check_binary_results(seed))
        return failure;
    return check_ternary_results(seed);
}

// Keep lane-private arrays in one SIMT frame. Use scalar stores for constant
// inputs so the compiler does not load initializer blocks from global memory.
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_heap_operations(int* values, const int* sorted)
{
    namespace s = ::asc::std;
    s::make_heap(values, values + 5, less{});
    s::push_heap(values, values + 6, less{});
    if (values[0] != 9 || !s::is_heap(values, values + 6))
        return 1;
    s::pop_heap(values, values + 6, less{});
    if (values[5] != 9 || !s::is_heap(values, values + 5))
        return 2;
    s::sort_heap(values, values + 5, less{});
    if (!s::equal(values, values + 6, sorted))
        return 3;
    s::make_heap(values, values + 5);
    s::push_heap(values, values + 6);
    s::pop_heap(values, values + 6);
    s::sort_heap(values, values + 5);
    if (!s::equal(values, values + 6, sorted))
        return 4;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_permutation_steps()
{
    namespace s = ::asc::std;
    int perms[3];
    volatile int* const perms_init = perms;
    perms_init[0] = 1;
    perms_init[1] = 1;
    perms_init[2] = 2;
    if (!s::next_permutation(perms, perms + 3) || perms[1] != 2 || !s::next_permutation(perms, perms + 3, less{}) ||
        perms[0] != 2 || s::next_permutation(perms, perms + 3) || perms[2] != 2 ||
        s::prev_permutation(perms, perms + 3, less{}) || perms[0] != 2 || !s::prev_permutation(perms, perms + 3) ||
        perms[1] != 2)
        return 5;
    s::iter_swap(perms, perms + 1);
    int pair[2];
    volatile int* const pair_init = pair;
    pair_init[0] = 3;
    pair_init[1] = 4;
    if (s::swap_ranges(perms, perms + 2, pair) != pair + 2 || perms[0] != 3 || perms[1] != 4 || pair[0] != 2 ||
        pair[1] != 1)
        return 6;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_operations(const int* sorted, int* sample)
{
    namespace s = ::asc::std;
    int range[4];
    volatile int* const range_init = range;
    range_init[0] = 4;
    range_init[1] = 1;
    range_init[2] = 2;
    range_init[3] = 1;
    if (s::ranges::sort(range) != range + 4 || !s::ranges::contains(range, 4) || s::ranges::find(range, 1) != range ||
        s::ranges::find_if(range, even{}) != range + 2 || s::ranges::find_if_not(range, even{}) != range ||
        s::ranges::min_element(range) != range || s::ranges::min(range) != 1 ||
        s::ranges::fold_left(range, 1, add{}) != 9)
        return 10;
    const auto descending = [](int a, int b) { return a > b; };
    if (s::equal(range, range + 3, range, range + 4) || s::is_heap(range, range + 4) ||
        s::is_sorted(sorted, sorted + 6, descending) || s::is_permutation(range, range + 4, sorted, sorted + 6) ||
        s::includes(range, range + 4, sorted, sorted + 6))
        return 12;
    int second[2];
    volatile int* const second_init = second;
    second_init[0] = 2;
    second_init[1] = 3;
    const s::ranges::binary_transform_result<int*, int*, int*> combined =
        s::ranges::transform(range, second, sample, add{});
    if (combined.in1 != range + 2 || combined.in2 != second + 2 || combined.out != sample + 2 || sample[0] != 3 ||
        sample[1] != 4)
        return 11;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int check_ordering_and_ranges(int seed)
{
    namespace s = ::asc::std;
    // Materialize the lane-private input and independent oracle with scalar
    // stores. CANN 9.3 can miscompile aggregate copies from global memory.
    int values[6];
    volatile int* const input = values;
    input[0] = seed;
    input[1] = 4;
    input[2] = 6;
    input[3] = 2;
    input[4] = 9;
    input[5] = 1;
    int sorted_storage[6];
    volatile int* const expected = sorted_storage;
    expected[0] = 1;
    expected[1] = 2;
    expected[2] = 4;
    expected[3] = 6;
    expected[4] = 7;
    expected[5] = 9;
    const int* const sorted = sorted_storage;
    if (const int failure = check_heap_operations(values, sorted))
        return failure;
    if (const int failure = check_permutation_steps())
        return failure;
    s::minstd_rand rng(17);
    s::shuffle(values, values + 6, rng);
    if (!s::is_permutation(values, values + 6, sorted))
        return 7;
    // Use scalar stores for the lane-private output as well as the input.
    int sample[8];
    volatile int* const output = sample;
    for (int i = 0; i < 8; ++i)
        output[i] = 0;
    if (s::sample(sorted, sorted + 6, sample, 9, rng) != sample + 6)
        return 8;
    if (!s::equal(sample, sample + 6, sorted))
        return 13;
    if (output[6] != 0 || output[7] != 0)
        return 14;
    if (s::sample(sorted, sorted + 6, sample, 0, rng) != sample)
        return 15;
    if (!s::equal(sample, sample + 6, sorted) || output[6] != 0 || output[7] != 0)
        return 16;
    if (s::sample(sorted, sorted + 6, sample, 3, rng) != sample + 3 || !s::is_sorted(sample, sample + 3) ||
        !s::includes(sorted, sorted + 6, sample, sample + 3))
        return 9;
    return check_range_operations(sorted, sample);
}

asc_stl_lib_api int check(int seed = 7)
{
    if (const int failure = search_and_copy_boundaries::check(seed))
        return 3000 + failure;
    if (const int failure = ordering_boundaries::check(seed))
        return 3100 + failure;
    if (const int failure = asc_stl_test_classic_algorithm::check(seed))
        return failure;
    if (const auto failure = asc_stl_private_sort_test::check(seed))
        return 25 + failure;
    if (asc_stl_v1_algorithm_test::evaluate() != 0)
        return 31;
    if (const int failure = check_ordering_and_ranges(seed))
        return failure;
    if (const auto failure = range_writes(seed))
        return 1100 + failure;
    if (const auto failure = range_results(seed))
        return 1200 + failure;
    return 0;
}
}  // namespace asc_stl_test_algorithm

#endif  // asc_stl_lib_guard_test_cases_asc_std_algorithm_device_checks_h
