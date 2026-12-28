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

#ifndef asc_stl_lib_guard_test_cases_asc_std_algorithm_support_classic_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_algorithm_support_classic_device_checks_h

#include <asc/iterator>
#include <asc/std/algorithm>

namespace asc_stl_test_classic_algorithm {
namespace s = ::asc::std;

struct movable {
    int value;
    asc_stl_lib_api explicit movable(int x) : value(x)
    {}
    movable(const movable&) = delete;
    movable& operator=(const movable&) = delete;
    asc_stl_lib_api movable& operator=(movable&& x) noexcept
    {
        value = x.value;
        x.value = -1;
        return *this;
    }
};

template <unsigned N>
asc_stl_lib_api bool matches(const int* actual, const int (&expected)[N])
{
    for (unsigned i = 0; i < N; ++i) {
        if (actual[i] != expected[i])
            return false;
    }
    return true;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_forward_transfers(
    int seed, const int (&source)[5], int (&out)[7])
{
    const int copied[] = {-51, seed, seed + 1, seed + 2, seed + 3, seed + 4, -52};
    if (s::copy(source, source + 5, out + 1) != out + 6 || !matches(out, copied))
        return 1;
    if (s::copy(source, source, out + 1) != out + 1 || s::copy_n(source, 0, out + 1) != out + 1 ||
        s::copy_n(source, -2, out + 1) != out + 1 || !matches(out, copied))
        return 2;
    if (s::copy_n(source + 1, 3, out + 1) != out + 4 || out[1] != seed + 1 || out[2] != seed + 2 ||
        out[3] != seed + 3 || out[4] != seed + 3 || out[0] != -51 || out[6] != -52)
        return 3;
    return 0;
}

asc_stl_lib_api int check_overlapping_copies(int seed)
{
    int overlap[] = {-61, seed, seed + 1, seed + 2, seed + 3, -62};
    if (s::copy(overlap + 2, overlap + 5, overlap + 1) != overlap + 4 || overlap[1] != seed + 1 ||
        overlap[2] != seed + 2 || overlap[3] != seed + 3 || overlap[0] != -61 || overlap[5] != -62)
        return 5;
    int right[] = {-71, seed, seed + 1, seed + 2, seed + 3, -72};
    if (s::copy_backward(right + 1, right + 4, right + 5) != right + 2 || right[1] != seed || right[2] != seed ||
        right[3] != seed + 1 || right[4] != seed + 2 || right[0] != -71 || right[5] != -72)
        return 6;
    return 0;
}

asc_stl_lib_api int transfers(int seed)
{
    const int source[] = {seed, seed + 1, seed + 2, seed + 3, seed + 4};
    int out[] = {-51, 0, 0, 0, 0, 0, -52};
    if (const int failure = check_forward_transfers(seed, source, out))
        return failure;
    const auto alternate = [seed](int x) { return (x - seed) % 2 == 0; };
    if (s::copy_if(source, source + 5, out + 1, alternate) != out + 4 || out[1] != seed || out[2] != seed + 2 ||
        out[3] != seed + 4 || out[4] != seed + 3 || out[0] != -51 || out[6] != -52)
        return 4;
    if (const int failure = check_overlapping_copies(seed))
        return failure;
    movable objects[] = {movable(-81), movable(seed), movable(seed + 1), movable(seed + 2), movable(-82)};
    if (s::move_backward(objects + 1, objects + 3, objects + 4) != objects + 2 || objects[0].value != -81 ||
        objects[1].value != -1 || objects[2].value != seed || objects[3].value != seed + 1 || objects[4].value != -82)
        return 7;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_predicate_search(int seed, const int (&data)[5])
{
    const auto at_least = [seed](int x) { return x >= seed; };
    if (s::find(data, data + 5, seed + 1) != data + 1 || s::find(data, data + 5, seed + 2) != data + 5 ||
        s::find_if(data, data + 5, [seed](int x) { return x > seed + 1; }) != data + 3 ||
        s::find_if_not(data, data + 5, at_least) != data + 5 || s::find_if_not(data, data, at_least) != data ||
        s::find_if_not(data, data + 5, [seed](int x) { return x < seed + 4; }) != data + 4)
        return 4;
    if (s::adjacent_find(data, data + 5) != data + 1 || s::adjacent_find(data, data + 1) != data + 1 ||
        s::adjacent_find(data, data + 5, [](int a, int b) { return b - a == 2; }) != data + 2)
        return 5;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_subsequence_and_partition(int seed, const int (&data)[5])
{
    const int present[] = {seed + 1, seed + 3};
    const int absent[] = {seed + 1, seed};
    if (s::search(data, data + 5, present, present + 2) != data + 2 ||
        s::search(data, data + 5, absent, absent + 2) != data + 5 ||
        s::search(data, data + 5, present, present) != data)
        return 6;
    const auto prefix = [seed](int x) { return x < seed + 3; };
    const int mixed[] = {seed, seed + 3, seed + 1};
    if (!s::is_partitioned(data, data + 5, prefix) || s::is_partitioned(mixed, mixed + 3, prefix) ||
        !s::is_partitioned(mixed, mixed, prefix))
        return 7;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_predicate_calls(int seed, const int (&data)[5])
{
    constexpr int length = sizeof(data) / sizeof(data[0]);
    struct predicate_case {
        int count;
        int value;
        int expected_calls;
        bool expected_result;
    };

    const predicate_case all_cases[] = {
        {0, seed - 1, 0, true},
        {1, seed, 1, true},
        {1, seed - 1, 1, false},
        {length, seed + 4, length, true},
        {length, seed - 1, 1, false},
        {length, seed, 2, false},
        {length, seed + 3, length, false},
    };
    for (const auto& test : all_cases) {
        int calls = 0;
        const auto at_most = [limit = test.value, &calls](int x) {
            ++calls;
            return x <= limit;
        };
        if (s::all_of(data, data + test.count, at_most) != test.expected_result || calls != test.expected_calls)
            return 1;
    }

    const predicate_case match_cases[] = {
        {0, seed + 1, 0, false},
        {1, seed, 1, true},
        {1, seed + 1, 1, false},
        {length, seed, 1, true},
        {length, seed + 1, 2, true},
        {length, seed + 4, length, true},
        {length, seed + 2, length, false},
    };
    for (const auto& test : match_cases) {
        int calls = 0;
        const auto matches = [value = test.value, &calls](int x) {
            ++calls;
            return x == value;
        };
        if (s::any_of(data, data + test.count, matches) != test.expected_result || calls != test.expected_calls)
            return 2;
        calls = 0;
        const bool expected_none = !test.expected_result;
        if (s::none_of(data, data + test.count, matches) != expected_none || calls != test.expected_calls)
            return 3;
    }
    return 0;
}

asc_stl_lib_api int predicates(int seed)
{
    const int data[] = {seed, seed + 1, seed + 1, seed + 3, seed + 4};
    if (const int failure = check_predicate_calls(seed, data))
        return failure;
    if (const int failure = check_predicate_search(seed, data))
        return failure;
    return check_subsequence_and_partition(seed, data);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_equal_bounds(const int (&left)[4], int seed)
{
    const s::pair<const int*, const int*> bounds(left + 1, left + 3);
    if (bounds.first != left + 1 || bounds.second != left + 3)
        return 12;
    if (s::lower_bound(left, left + 4, seed + 1) != left + 1 || s::upper_bound(left, left + 4, seed + 1) != left + 3)
        return 13;
    const auto equal = s::equal_range(left, left + 4, seed + 1);
    const auto missing = s::equal_range(left, left + 4, seed + 2);

    if (equal.first != left + 1 || equal.second != left + 3) {
        int begin_index = 5;
        int end_index = 5;
        for (int i = 0; i <= 4; ++i) {
            if (equal.first == left + i)
                begin_index = i;
            if (equal.second == left + i)
                end_index = i;
        }
        return 20 + 10 * begin_index + end_index;
    }
    if (missing.first != left + 3 || missing.second != left + 3)
        return 8;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_merge_and_union(
    const int (&left)[4], const int (&right)[4], int (&out)[10], int seed)
{
    const int merged[] = {-91, seed, seed + 1, seed + 1, seed + 1, seed + 3, seed + 4, seed + 4, seed + 4, -92};
    if (s::merge(left, left + 4, right, right + 4, out + 1) != out + 9 || !matches(out, merged))
        return 2;
    for (int i = 1; i < 9; ++i)
        out[i] = -93;
    const int united[] = {-91, seed, seed + 1, seed + 1, seed + 3, seed + 4, seed + 4, -93, -93, -92};
    if (s::set_union(left, left + 4, right, right + 4, out + 1) != out + 7 || !matches(out, united))
        return 3;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_set_differences(
    const int (&left)[4], const int (&right)[4], int (&out)[10], int seed)
{
    for (int i = 1; i < 9; ++i)
        out[i] = -93;
    if (s::set_difference(left, left + 4, right, right + 4, out + 1) != out + 3 || out[1] != seed ||
        out[2] != seed + 1 || out[3] != -93 || out[0] != -91 || out[9] != -92)
        return 4;
    for (int i = 1; i < 9; ++i)
        out[i] = -93;
    if (s::set_symmetric_difference(left, left + 4, right, right + 4, out + 1) != out + 5 || out[1] != seed ||
        out[2] != seed + 1 || out[3] != seed + 3 || out[4] != seed + 4 || out[5] != -93 || out[0] != -91 ||
        out[9] != -92)
        return 5;
    return 0;
}

template <class CompareType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_partial_ordering(int seed, const CompareType& compare)
{
    const int input[] = {seed + 3, seed + 1, seed + 4, seed, seed + 1};
    int partial[] = {seed + 3, seed + 1, seed + 4, seed, seed + 1};
    s::partial_sort(partial, partial + 3, partial + 5);
    const bool tail_preserved =
        (partial[3] == seed + 3 && partial[4] == seed + 4) || (partial[3] == seed + 4 && partial[4] == seed + 3);
    if (partial[0] != seed || partial[1] != seed + 1 || partial[2] != seed + 1 || !tail_preserved)
        return 6;
    int top[5] = {};
    top[0] = -94;
    top[4] = -95;
    if (s::partial_sort_copy(input, input + 5, top + 1, top + 4, compare) != top + 4 || top[1] != seed + 4 ||
        top[2] != seed + 3 || top[3] != seed + 1 || top[0] != -94 || top[4] != -95 ||
        s::partial_sort_copy(input, input, top + 1, top + 4) != top + 1)
        return 7;
    return 0;
}

asc_stl_lib_api int ordered_ranges(int seed)
{
    const int left[] = {seed, seed + 1, seed + 1, seed + 4};
    const int right[] = {seed + 1, seed + 3, seed + 4, seed + 4};
    if (const int failure = check_equal_bounds(left, seed))
        return failure;
    const auto compare = [](int a, int b) { return a > b; };
    const int reverse[] = {seed + 4, seed + 1, seed + 1, seed};
    if (s::lower_bound(left, left + 4, seed - 1) != left || s::upper_bound(left, left + 4, seed + 4) != left + 4)
        return 9;
    if (!s::binary_search(left, left + 4, seed + 1) || s::binary_search(left, left + 4, seed + 2) ||
        s::binary_search(left, left, seed))
        return 10;
    if (!s::binary_search(reverse, reverse + 4, seed + 1, compare))
        return 11;

    int out[] = {-91, 0, 0, 0, 0, 0, 0, 0, 0, -92};
    if (const int failure = check_merge_and_union(left, right, out, seed))
        return failure;
    if (const int failure = check_set_differences(left, right, out, seed))
        return failure;
    return check_partial_ordering(seed, compare);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_filtered_replacement(
    int (&values)[4], int (&out)[6], int seed)
{
    const auto initial = [seed](int x) { return x == seed; };
    if (s::remove_copy(values, values + 4, out + 1, seed) != out + 3 || out[1] != seed + 1 || out[2] != seed + 3 ||
        out[3] != 0 || out[0] != -101 || out[5] != -102 ||
        s::remove_copy_if(values, values + 4, out + 1, initial) != out + 3 || out[1] != seed + 1 ||
        out[2] != seed + 3 || out[3] != 0 || values[0] != seed)
        return 1;
    const int replaced[] = {-101, seed + 9, seed + 1, seed + 9, seed + 3, -102};
    if (s::replace_copy(values, values + 4, out + 1, seed, seed + 9) != out + 5 || !matches(out, replaced))
        return 2;
    out[1] = -103;
    if (s::replace_copy_if(values, values + 4, out + 1, initial, seed + 9) != out + 5 || !matches(out, replaced))
        return 3;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_generated_outputs(int (&values)[4], int (&out)[6], int seed)
{
    const int reversed[] = {-101, seed + 3, seed, seed + 1, seed, -102};
    const int rotated[] = {-101, seed, seed + 3, seed, seed + 1, -102};
    if (s::reverse_copy(values, values + 4, out + 1) != out + 5 || !matches(out, reversed) ||
        s::rotate_copy(values, values + 2, values + 4, out + 1) != out + 5 || !matches(out, rotated))
        return 5;
    int generated = 0;
    s::generate(out + 1, out + 5, [seed, &generated]() { return seed + generated++; });
    s::generate(out + 1, out + 1, [&generated]() { return ++generated; });
    int sum = 0;
    s::for_each(out + 1, out + 5, [&sum](int x) { sum += x; });
    if (generated != 4 || sum != 4 * seed + 6 || out[1] != seed || out[4] != seed + 3 || out[0] != -101 ||
        out[5] != -102)
        return 6;
    return 0;
}

asc_stl_lib_api int modifiers(int seed)
{
    int values[] = {seed, seed + 1, seed, seed + 3};
    int out[] = {-101, 0, 0, 0, 0, -102};
    if (const int failure = check_filtered_replacement(values, out, seed))
        return failure;
    s::replace(values, values + 4, seed, seed + 2);
    if (values[0] != seed + 2 || values[1] != seed + 1 || values[2] != seed + 2 || values[3] != seed + 3)
        return 7;
    s::replace_if(values, values + 4, [seed](int x) { return x == seed + 2; }, seed);
    if (values[0] != seed || values[2] != seed || values[1] != seed + 1 || values[3] != seed + 3)
        return 4;
    return check_generated_outputs(values, out, seed);
}

asc_stl_lib_api int searching(int seed)
{
    const int data[] = {seed, seed + 1, seed + 1, seed + 3, seed + 1, seed + 1};
    const int pair[] = {seed + 1, seed + 1};
    const int choices[] = {seed + 5, seed + 3};
    const auto is_match = [seed](int x) { return x == seed + 1; };
    if (s::count(data, data + 6, seed + 1) != 4 || s::count(data, data, seed) != 0)
        return 1;
    if (s::count_if(data, data + 6, is_match) != 4 || s::count_if(data, data, is_match) != 0)
        return 2;
    if (s::find_end(data, data + 6, pair, pair + 2) != data + 4 || s::find_end(data, data + 6, pair, pair) != data + 6)
        return 3;
    if (s::find_first_of(data, data + 6, choices, choices + 2) != data + 3 ||
        s::find_first_of(data, data + 6, choices, choices + 1) != data + 6)
        return 4;
    if (s::search_n(data, data + 6, 2, seed + 1) != data + 1 || s::search_n(data, data + 6, 3, seed + 1) != data + 6 ||
        s::search_n(data, data + 6, 0, seed) != data)
        return 5;
    // A 32-bit count must not truncate the distance to the end of a logical range.
    const ::asc::counting_iterator<long long, long long> first(seed);
    const auto last = first + (1LL << 32);
    if (s::search_n(first, last, 1U, seed) != first ||
        s::search_n(first, first + 2, (1ULL << 32) + 1, seed) != first + 2)
        return 8;
    const auto mismatch = s::mismatch(data + 1, data + 4, pair, pair + 2);
    if (mismatch.first != data + 3 || mismatch.second != pair + 2)
        return 6;
    if (!s::lexicographical_compare(pair, pair + 2, data + 1, data + 4) ||
        s::lexicographical_compare(data + 1, data + 4, pair, pair + 2))
        return 7;
    return 0;
}

asc_stl_lib_api int extrema(int seed)
{
    const int data[] = {seed + 3, seed, seed + 3, seed};
    if (&s::min(data[0], data[1]) != data + 1 || &s::min(data[1], data[3]) != data + 1)
        return 1;
    if (&s::max(data[1], data[0]) != data || &s::max(data[0], data[2]) != data)
        return 2;
    if (s::min_element(data, data + 4) != data + 1 || s::min_element(data, data) != data)
        return 3;
    if (s::max_element(data, data + 4) != data || s::max_element(data, data) != data)
        return 4;
    const auto bounds = s::minmax(data[1], data[3]);
    if (&bounds.first != data + 1 || &bounds.second != data + 3)
        return 5;
    const auto positions = s::minmax_element(data, data + 4);
    const auto empty = s::minmax_element(data, data);
    if (positions.first != data + 1 || positions.second != data + 2 || empty.first != data || empty.second != data)
        return 6;
    if (s::is_heap_until(data + 1, data + 4) != data + 2 || s::is_heap_until(data, data + 2) != data + 2)
        return 7;
    if (s::is_sorted_until(data + 1, data + 4) != data + 3 || s::is_sorted_until(data, data) != data)
        return 8;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_in_place_transforms(int (&out)[5], int seed)
{
    const int transformed[] = {-21, seed + 2, seed + 3, seed + 2, -22};
    const auto plus_two = [](int x) { return x + 2; };
    if (s::transform(out + 1, out + 4, out + 1, plus_two) != out + 4 || !matches(out, transformed))
        return 5;
    const int delta[] = {seed, seed + 1, seed - 1};
    const int difference[] = {-21, 2, 2, 3, -22};
    const auto subtract = [](int x, int y) { return x - y; };
    if (s::transform(out + 1, out + 4, delta, out + 1, subtract) != out + 4 || !matches(out, difference))
        return 6;
    return 0;
}

asc_stl_lib_api int check_moved_values(int seed)
{
    movable from[] = {movable(seed), movable(seed + 1)};
    movable to[] = {movable(-1), movable(-1), movable(-23)};
    if (s::move(from, from + 2, to) != to + 2 || to[0].value != seed || to[1].value != seed + 1 || to[2].value != -23 ||
        from[0].value != -1 || from[1].value != -1)
        return 7;
    return 0;
}

asc_stl_lib_api int writes(int seed)
{
    int out[] = {-21, 0, 0, 0, -22};
    s::fill(out + 1, out + 4, seed);
    const int filled[] = {-21, seed, seed, seed, -22};
    if (!matches(out, filled))
        return 1;
    const int refilled[] = {-21, seed + 1, seed + 1, seed, -22};
    if (s::fill_n(out + 1, 2, seed + 1) != out + 3 || !matches(out, refilled) || s::fill_n(out + 1, -1, 0) != out + 1 ||
        !matches(out, refilled))
        return 2;
    int written = 0;
    const auto next = [seed, &written]() { return seed + written++; };
    const int generated[] = {-21, seed, seed + 1, seed, -22};
    if (s::generate_n(out + 1, 2, next) != out + 3 || !matches(out, generated) ||
        s::generate_n(out + 1, 0, next) != out + 1 || written != 2)
        return 3;
    int total = 0;
    const auto accumulate = [&total](int x) { total += x; };
    if (s::for_each_n(out + 1, 2, accumulate) != out + 3 || total != 2 * seed + 1 ||
        s::for_each_n(out + 1, 0, accumulate) != out + 1 || total != 2 * seed + 1)
        return 4;
    if (const int failure = check_in_place_transforms(out, seed))
        return failure;
    return check_moved_values(seed);
}

asc_stl_lib_api int check_unique_runs(int seed)
{
    int runs[] = {seed, seed, seed + 1, seed, seed};
    int compact[] = {0, 0, 0, -31};
    if (s::unique_copy(runs, runs + 5, compact) != compact + 3 || compact[0] != seed || compact[1] != seed + 1 ||
        compact[2] != seed || compact[3] != -31)
        return 3;
    if (s::unique(runs, runs + 5) != runs + 3 || runs[0] != seed || runs[1] != seed + 1 || runs[2] != seed)
        return 4;
    return 0;
}

asc_stl_lib_api int check_rotations_and_shifts(int seed)
{
    int order[] = {seed, seed + 1, seed + 2, seed + 3};
    s::reverse(order, order + 4);
    const int descending[] = {seed + 3, seed + 2, seed + 1, seed};
    if (!matches(order, descending))
        return 5;
    const int rotated[] = {seed + 2, seed + 1, seed, seed + 3};
    if (s::rotate(order, order + 1, order + 4) != order + 3 || !matches(order, rotated) ||
        s::rotate(order, order, order + 4) != order + 4 || !matches(order, rotated))
        return 6;
    if (s::shift_left(order, order + 4, 1) != order + 3 || order[0] != seed + 1 || order[1] != seed ||
        order[2] != seed + 3 || s::shift_left(order, order + 4, 6) != order)
        return 7;
    if (s::shift_right(order, order + 4, 1) != order + 1 || order[1] != seed + 1 || order[2] != seed ||
        order[3] != seed + 3 || s::shift_right(order, order + 4, 0) != order)
        return 8;
    return 0;
}

template <class IsSeedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_partition_positions(int seed, const IsSeedType& is_seed)
{
    const int original[] = {seed, seed + 1, seed, seed + 2};
    int yes[] = {0, 0, -32};
    int no[] = {0, 0, -33};
    const auto split = s::partition_copy(original, original + 4, yes, no, is_seed);
    if (split.first != yes + 2 || split.second != no + 2 || yes[0] != seed || yes[1] != seed || no[0] != seed + 1 ||
        no[1] != seed + 2 || yes[2] != -32 || no[2] != -33)
        return 9;
    int mixed[] = {seed + 1, seed, seed + 2, seed};
    if (s::partition(mixed, mixed + 4, is_seed) != mixed + 2 || mixed[0] != seed || mixed[1] != seed ||
        mixed[2] + mixed[3] != 2 * seed + 3 || mixed[2] == mixed[3])
        return 10;
    if (s::partition_point(mixed, mixed + 4, is_seed) != mixed + 2 ||
        s::partition_point(mixed, mixed, is_seed) != mixed)
        return 11;
    return 0;
}

asc_stl_lib_api int reorder(int seed)
{
    int values[] = {seed, seed + 1, seed, seed + 2, seed + 1};
    const auto is_seed = [seed](int x) { return x == seed; };
    if (s::remove(values, values + 5, seed) != values + 3 || values[0] != seed + 1 || values[1] != seed + 2 ||
        values[2] != seed + 1)
        return 1;
    const auto not_second = [seed](int x) { return x != seed + 1; };
    if (s::remove_if(values, values + 3, not_second) != values + 2 || values[0] != seed + 1 || values[1] != seed + 1)
        return 2;
    if (const int failure = check_unique_runs(seed))
        return failure;
    if (const int failure = check_rotations_and_shifts(seed))
        return failure;
    return check_partition_positions(seed, is_seed);
}

asc_stl_lib_api int selection(int seed)
{
    const int left[] = {seed, seed + 1, seed + 1, seed + 2};
    const int right[] = {seed + 1, seed + 1, seed + 1, seed + 3};
    int output[] = {0, 0, -41};
    if (s::set_intersection(left, left + 4, right, right + 4, output) != output + 2 || output[0] != seed + 1 ||
        output[1] != seed + 1 || output[2] != -41)
        return 1;
    int values[] = {seed + 3, seed + 1, seed, seed + 4, seed + 1};
    s::nth_element(values, values + 2, values + 5);
    if (values[2] != seed + 1 || values[0] > values[2] || values[1] > values[2] || values[3] < values[2] ||
        values[4] < values[2])
        return 2;
    return 0;
}

#if !asc_stl_lib_detail_simt_compilation()
asc_stl_lib_api int stable_order(int seed)
{
    struct record {
        int key;
        int order;
    };
    record data[] = {{seed, 0}, {seed + 1, 1}, {seed, 2}, {seed + 1, 3}};
    const auto compare = [](const record& a, const record& b) { return a.key < b.key; };
    s::inplace_merge(data, data + 2, data + 4, compare);
    if (data[0].order != 0 || data[1].order != 2 || data[2].order != 1 || data[3].order != 3)
        return 1;
    const auto later = [seed](const record& r) { return r.key > seed; };
    if (s::stable_partition(data, data + 4, later) != data + 2 || data[0].order != 1 || data[1].order != 3 ||
        data[2].order != 0 || data[3].order != 2 || s::stable_partition(data, data, later) != data)
        return 2;
    record sort_values[] = {{seed + 1, 0}, {seed, 1}, {seed + 1, 2}, {seed, 3}, {seed + 1, 4}};
    s::stable_sort(sort_values, sort_values + 5, compare);
    if (sort_values[0].order != 1 || sort_values[1].order != 3 || sort_values[2].order != 0 ||
        sort_values[3].order != 2 || sort_values[4].order != 4)
        return 3;
    return 0;
}
#endif

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_rotation_boundaries(
    int (&input)[2], int (&output)[3], int seed)
{
    output[1] = -42;
    s::reverse(input, input + 1);
    if (input[0] != seed || input[1] != seed + 1 || s::reverse_copy(input, input, output + 1) != output + 1 ||
        output[1] != -42 || s::rotate(input, input + 2, input + 2) != input || input[0] != seed || input[1] != seed + 1)
        return 4;
    if (s::rotate_copy(input, input + 1, input + 1, output + 1) != output + 2 || output[1] != seed || output[2] != -43)
        return 5;
    if (s::shift_left(input, input + 2, 0) != input + 2 || input[0] != seed || input[1] != seed + 1 ||
        s::shift_right(input, input + 2, 2) != input + 2)
        return 6;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_empty_transforms(int (&input)[2], int seed)
{
    int untouched = seed + 10;
    if (s::swap_ranges(input, input, &untouched) != &untouched || untouched != seed + 10)
        return 8;
    int calls = 0;
    auto increment = [&calls](int x) {
        ++calls;
        return x + 1;
    };
    auto add = [&calls](int x, int y) {
        ++calls;
        return x + y;
    };
    if (s::transform(input, input, &untouched, increment) != &untouched ||
        s::transform(input, input, input, &untouched, add) != &untouched || calls != 0 || untouched != seed + 10)
        return 9;
    return 0;
}

asc_stl_lib_api int mutation_boundaries(int seed)
{
    int input[] = {seed, seed + 1};
    int output[] = {-41, -42, -43};
    auto absent = [seed](int x) { return x < seed; };
    int victim = seed;
    if (s::remove_if(input, input + 2, absent) != input + 2 ||
        s::remove_if(&victim, &victim + 1, [seed](int x) { return x == seed; }) != &victim)
        return 1;
    s::replace(input, input, seed, -1);
    s::replace(input, input + 2, seed - 1, -1);
    s::replace_if(input, input + 2, absent, -1);
    if (input[0] != seed || input[1] != seed + 1)
        return 2;
    if (s::replace_copy(input, input, output + 1, seed, -1) != output + 1 ||
        s::replace_copy_if(input, input + 1, output + 1, absent, -1) != output + 2 || output[0] != -41 ||
        output[1] != seed || output[2] != -43)
        return 3;
    if (const int failure = check_rotation_boundaries(input, output, seed))
        return failure;
    output[1] = -42;
    int duplicates[] = {seed, seed, seed};
    if (s::unique(duplicates, duplicates) != duplicates || s::unique(duplicates, duplicates + 3) != duplicates + 1 ||
        s::unique_copy(duplicates, duplicates, output + 1) != output + 1 || output[1] != -42)
        return 7;
    return check_empty_transforms(input, seed);
}

asc_stl_lib_api int ordered_and_random_boundaries(int seed)
{
    int singleton[] = {seed};
    int guard[] = {-71, -72, -73};
    if (s::set_intersection(singleton, singleton, singleton, singleton + 1, guard + 1) != guard + 1 ||
        s::set_difference(singleton, singleton + 1, singleton, singleton + 1, guard + 1) != guard + 1 ||
        s::set_symmetric_difference(singleton, singleton + 1, singleton, singleton + 1, guard + 1) != guard + 1 ||
        guard[1] != -72)
        return 1;
    if (s::set_union(singleton, singleton + 1, singleton, singleton, guard + 1) != guard + 2 || guard[0] != -71 ||
        guard[1] != seed || guard[2] != -73)
        return 2;
    if (s::upper_bound(singleton, singleton + 1, seed - 1) != singleton ||
        s::upper_bound(singleton, singleton, seed) != singleton)
        return 3;
    s::minstd_rand rng(17);
    s::shuffle(singleton, singleton, rng);
    s::shuffle(singleton, singleton + 1, rng);
    s::sort(singleton, singleton);
    s::sort_heap(singleton, singleton + 1);
    if (singleton[0] != seed)
        return 4;
#if !asc_stl_lib_detail_simt_compilation()
    int calls = 0;
    s::stable_sort(singleton, singleton, [&calls](int a, int b) {
        ++calls;
        return a < b;
    });
    s::stable_sort(singleton, singleton + 1);
    if (calls != 0 || singleton[0] != seed)
        return 5;
#endif
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    if (const int failure = mutation_boundaries(seed))
        return 1800 + failure;
    if (const int failure = ordered_and_random_boundaries(seed))
        return 1900 + failure;
    if (const int failure = transfers(seed))
        return 100 + failure;
    if (const int failure = predicates(seed))
        return 200 + failure;
    if (const int failure = ordered_ranges(seed))
        return 300 + failure;
    if (const int failure = modifiers(seed))
        return 400 + failure;
    if (const int failure = searching(seed))
        return 600 + failure;
    if (const int failure = extrema(seed))
        return 700 + failure;
    if (const int failure = writes(seed))
        return 800 + failure;
    if (const int failure = reorder(seed))
        return 900 + failure;
    if (const int failure = selection(seed))
        return 1000 + failure;
#if !asc_stl_lib_detail_simt_compilation()
    if (const int failure = stable_order(seed))
        return 500 + failure;
#endif
    return 0;
}
}  // namespace asc_stl_test_classic_algorithm

#endif  // asc_stl_lib_guard_test_cases_asc_std_algorithm_support_classic_device_checks_h
