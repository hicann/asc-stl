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

#ifndef asc_stl_lib_guard_test_cases_asc_std_algorithm_support_ordering_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_algorithm_support_ordering_boundaries_h

#include <asc/std/algorithm>
#include <asc/std/array>
#include <asc/std/type_traits>

namespace asc_stl_test_algorithm::ordering_boundaries {
namespace s = ::asc::std;
namespace r = ::asc::std::ranges;

struct decreasing {
    asc_stl_lib_api constexpr bool operator()(int a, int b) const
    {
        return a > b;
    }
};

asc_stl_lib_api int check_heap_duplicates(int value)
{
    int heap[] = {-201, value, value + 1, value + 1, -202};
    int* first = heap + 1;
    s::make_heap(first, first + 2);
    s::push_heap(first, first + 3);
    if (!s::is_heap(first, first + 3) || first[0] != value + 1 || s::count(first, first + 3, value + 1) != 2)
        return 60;
    s::pop_heap(first, first + 3);
    if (first[2] != value + 1 || first[0] != value + 1 || first[1] != value || heap[0] != -201 || heap[4] != -202)
        return 58;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_permutation_edges(int value, int* one, int (&guards)[3])
{
    int equal[] = {value, value, value};
    if (s::next_permutation(one, one) || s::next_permutation(one, one + 1, decreasing{}) ||
        s::next_permutation(equal, equal + 3) || guards[0] != -201 || guards[2] != -202 || one[0] != value)
        return 50;
    if (s::prev_permutation(one, one) || s::prev_permutation(one, one + 1, decreasing{}) ||
        s::prev_permutation(equal, equal + 3) || guards[0] != -201 || guards[2] != -202 || one[0] != value ||
        equal[0] != value || equal[1] != value || equal[2] != value)
        return 59;
    return 0;
}

asc_stl_lib_api int heaps_and_permutations(int value)
{
    int guards[] = {-201, value, -202};
    int* one = guards + 1;
    s::make_heap(one, one);
    s::make_heap(one, one + 1, decreasing{});
    if (one[0] != value || guards[0] != -201 || guards[2] != -202)
        return 39;

    s::push_heap(one, one + 1);
    if (one[0] != value || guards[0] != -201 || guards[2] != -202)
        return 60;
    s::pop_heap(one, one + 1);
    if (one[0] != value || guards[0] != -201 || guards[2] != -202)
        return 58;

    if (const int failure = check_heap_duplicates(value))
        return failure;
    return check_permutation_edges(value, one, guards);
}

asc_stl_lib_api int extrema(int value)
{
    const int a[] = {value + 5, value, value + 5, value};
    if (&s::max(a[0], a[1], decreasing{}) != a + 1 || &s::max(a[0], a[2], decreasing{}) != a)
        return 40;
    if (&s::min(a[1], a[0], decreasing{}) != a || &s::min(a[1], a[3], decreasing{}) != a + 1)
        return 43;
    if (s::max_element(a, a + 4, decreasing{}) != a + 1 || s::max_element(a, a + 1) != a)
        return 41;
    if (s::min_element(a, a + 4, decreasing{}) != a || s::min_element(a, a + 1) != a)
        return 44;
    const auto increasing_pair = s::minmax(a[0], a[1]);
    const auto decreasing_pair = s::minmax(a[0], a[1], decreasing{});
    if (&increasing_pair.first != a + 1 || &increasing_pair.second != a || &decreasing_pair.first != a ||
        &decreasing_pair.second != a + 1)
        return 45;
    const auto single = s::minmax_element(a, a + 1);
    const auto reversed = s::minmax_element(a, a + 4, decreasing{});
    if (single.first != a || single.second != a || reversed.first != a || reversed.second != a + 3)
        return 46;
    return 0;
}

asc_stl_lib_api int check_move_overlap(int value)
{
    int moved[] = {-201, value, value + 1, value + 2, -202};
    if (s::move(moved + 2, moved + 2, moved + 1) != moved + 1 || moved[1] != value ||
        s::move(moved + 2, moved + 4, moved + 1) != moved + 3 || moved[1] != value + 1 || moved[2] != value + 2 ||
        moved[0] != -201 || moved[4] != -202)
        return 48;
    if (s::move_backward(moved + 1, moved + 1, moved + 3) != moved + 3 || moved[2] != value + 2 ||
        s::move_backward(moved + 1, moved + 2, moved + 3) != moved + 2 || moved[2] != value + 1 || moved[0] != -201 ||
        moved[4] != -202)
        return 49;
    return 0;
}

asc_stl_lib_api int merging_and_moving(int value)
{
    const int a[] = {value, value + 1};
    // Initialize lane-private sentinels directly. Copying a constant block can
    // generate an unaligned UB access on the SIMT path.
    int merged[4];
    for (int i = 0; i != 4; ++i)
        merged[i] = -201 - i;
    if (s::merge(a, a, a, a, merged + 1) != merged + 1 || merged[1] != -202 ||
        s::merge(a, a, a, a + 2, merged + 1) != merged + 3 || merged[1] != value || merged[2] != value + 1)
        return 42;
    merged[1] = -202;
    merged[2] = -203;
    if (s::merge(a, a + 2, a, a, merged + 1) != merged + 3 || merged[1] != value || merged[2] != value + 1 ||
        merged[0] != -201 || merged[3] != -204)
        return 42;
    const int b[] = {value, value + 1};
    const auto equal = s::mismatch(a, a + 2, b);
    const auto empty_left = s::mismatch(a, a, b, b + 2);
    const auto empty_right = s::mismatch(a, a + 2, b, b);
    const auto different = s::mismatch(a, a + 1, b + 1, [](int l, int r) { return l == r; });
    if (equal.first != a + 2 || equal.second != b + 2 || empty_left.first != a || empty_left.second != b ||
        empty_right.first != a || empty_right.second != b || different.first != a || different.second != b + 1)
        return 47;

    return check_move_overlap(value);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_partial_order(int (&slots)[5], int value)
{
    int* a = slots + 1;
    s::nth_element(a, a + 3, a + 3);
    s::nth_element(a, a, a + 3, decreasing{});
    if (a[0] != value + 2)
        return 52;
    s::nth_element(a, a + 2, a + 3, decreasing{});
    if (a[2] != value || slots[0] != -201 || slots[4] != -202)
        return 52;
    s::partial_sort(a, a, a + 3);
    if (s::count(a, a + 3, value) != 1 || s::count(a, a + 3, value + 1) != 1 || s::count(a, a + 3, value + 2) != 1 ||
        slots[0] != -201 || slots[4] != -202)
        return 53;
    s::partial_sort(a, a + 3, a + 3);
    if (a[0] != value || a[1] != value + 1 || a[2] != value + 2 || slots[0] != -201 || slots[4] != -202)
        return 53;
    return 0;
}

asc_stl_lib_api int partial_order(int value)
{
    int slots[] = {-201, value + 2, value, value + 1, -202};
    if (const int failure = check_partial_order(slots, value))
        return failure;

    // Keep both ranges in the same SIMT frame and initialize the output sentinels per lane.
    int* a = slots + 1;
    int out[5];
    for (int i = 0; i != 5; ++i)
        out[i] = -201 - i;
    if (s::partial_sort_copy(a, a + 3, out + 1, out + 1) != out + 1 || out[1] != -202)
        return 54;
    if (s::partial_sort_copy(a, a + 2, out + 1, out + 4, decreasing{}) != out + 3 || out[1] != value + 1 ||
        out[2] != value || out[0] != -201 || out[3] != -204 || out[4] != -205)
        return 54;
    return 0;
}

template <class YesType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_left_partition(
    int value, int (&a)[2], int (&left)[3], int (&right)[3], const YesType& yes)
{
    const auto empty = s::partition_copy(a, a, left, right, yes);
    if (empty.first != left || empty.second != right || left[0] != -201 || right[0] != -204)
        return 56;
    const auto all_left = s::partition_copy(a, a + 2, left, right, yes);
    if (all_left.first != left + 2 || all_left.second != right || left[0] != value || left[1] != value ||
        right[0] != -204 || right[1] != -205 || left[2] != -203)
        return 56;
    return 0;
}

template <class NoType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_right_partition(
    int value, int (&a)[2], int (&left)[3], int (&right)[3], const NoType& no)
{
    left[0] = -201;
    left[1] = -202;
    const auto all_right = s::partition_copy(a, a + 2, left, right, no);
    if (all_right.first != left || all_right.second != right + 2 || left[0] != -201 || left[1] != -202 ||
        right[0] != value || right[1] != value || right[2] != -206)
        return 56;
    return 0;
}

template <class NoType, class YesType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_removal_outputs(
    int value, int (&left)[3], int (&right)[3], const NoType& no, const YesType& yes)
{
    const int src[] = {value, value};
    if (s::remove_copy(src, src, left, value + 1) != left || s::remove_copy(src, src + 2, left, value) != left ||
        left[0] != -201 || left[1] != -202 || s::remove_copy(src, src + 2, left, value + 1) != left + 2 ||
        left[0] != value || left[1] != value || left[2] != -203)
        return 71;
    right[0] = -204;
    right[1] = -205;
    if (s::remove_copy_if(src, src, right, no) != right || s::remove_copy_if(src, src + 2, right, yes) != right ||
        right[0] != -204 || right[1] != -205 || s::remove_copy_if(src, src + 2, right, no) != right + 2 ||
        right[0] != value || right[1] != value || right[2] != -206)
        return 72;
    return 0;
}

asc_stl_lib_api int partitions_and_removal(int value)
{
    int a[] = {value, value};
    const auto yes = [value](int x) { return x == value; };
    const auto no = [value](int x) { return x != value; };
    if (s::partition(a, a, yes) != a || s::partition(a, a + 2, yes) != a + 2 || s::partition(a, a + 2, no) != a)
        return 55;
    if (s::partition_point(a, a + 2, yes) != a + 2 || s::partition_point(a, a + 2, no) != a)
        return 57;
    int left[3], right[3];
    for (int i = 0; i != 3; ++i) {
        left[i] = -201 - i;
        right[i] = -204 - i;
    }
    if (const int failure = check_left_partition(value, a, left, right, yes))
        return failure;
    if (const int failure = check_right_partition(value, a, left, right, no))
        return failure;
    if (s::remove(a, a, value) != a || s::remove(a, a + 2, value + 1) != a + 2 || a[0] != value || a[1] != value ||
        s::remove(a, a + 2, value) != a)
        return 70;
    return check_removal_outputs(value, left, right, no, yes);
}

struct record {
    int key;
    int payload;
};
struct key_of {
    asc_stl_lib_api constexpr int operator()(record item) const
    {
        return item.key;
    }
};
struct counter {
    int calls;
    int sum;
    asc_stl_lib_api void operator()(int key)
    {
        ++calls;
        sum += key;
    }
};

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_range_visits(int value, record (&data)[3])
{
    const auto empty_each = r::for_each(data, data, counter{0, 5}, key_of{});
    s::array<record, 0> empty_range{};
    const auto empty_object = r::for_each(empty_range, counter{0, 5}, key_of{});
    if (empty_each.in != data || empty_each.fun.calls != 0 || empty_each.fun.sum != 5 ||
        empty_object.in != empty_range.end() || empty_object.fun.calls != 0 || empty_object.fun.sum != 5)
        return 63;
    const auto zero = r::for_each_n(data, 0, counter{0, 5}, key_of{});
    const auto one = r::for_each_n(data, 1, counter{0, 5}, key_of{});
    if (zero.in != data || zero.fun.calls != 0 || zero.fun.sum != 5 || one.in != data + 1 || one.fun.calls != 1 ||
        one.fun.sum != 5 + value)
        return 64;
    return 0;
}

asc_stl_lib_api int range_algorithms(int value)
{
    record data[] = {{value, 1}, {value, 2}, {value + 1, 3}};
    const auto present = [value](int k) { return k == value; };
    const auto missing = [value](int k) { return k < value; };
    const auto all = [value](int k) { return k >= value; };
    if (r::find_if(data, data, present, key_of{}) != data || r::find_if(data, missing, key_of{}) != data + 3)
        return 61;
    if (r::find_if_not(data, data, present, key_of{}) != data || r::find_if_not(data, all, key_of{}) != data + 3 ||
        r::find_if_not(data, present, key_of{}) != data + 2)
        return 62;
    if (const int failure = check_range_visits(value, data))
        return failure;
    const record& tie = r::min(data[0], data[1], r::less{}, key_of{});
    record single[] = {{value + 1, 7}};
    const record lowest = r::min(single, r::less{}, key_of{});
    if (&tie != data || lowest.key != value + 1 || lowest.payload != 7)
        return 68;
    if (r::min_element(data, data, r::less{}, key_of{}) != data || r::min_element(data, r::less{}, key_of{}) != data)
        return 69;
    return 0;
}

struct conversion {
    int value;
    asc_stl_lib_api constexpr operator int() const&
    {
        return value;
    }
    asc_stl_lib_api constexpr operator int() &&
    {
        return -value;
    }
};
struct unavailable {};
struct movable_only {
    asc_stl_lib_api constexpr operator int() &&
    {
        return 1;
    }
};
using converted = r::in_fun_result<int, int>;
static_assert(!s::is_convertible_v<r::for_each_n_result<int, unavailable>, converted>);
static_assert(!s::is_convertible_v<r::for_each_result<unavailable, int>, converted>);
static_assert(!s::is_convertible_v<const r::in_fun_result<movable_only, int>&, converted>);
static_assert(s::is_convertible_v<r::in_fun_result<movable_only, int>&&, converted>);

asc_stl_lib_api int result_conversions(int value)
{
    const r::in_fun_result<conversion, conversion> src{{value}, {value + 1}};
    const r::for_each_n_result<int, int> copied = src;
    if (copied.in != value || copied.fun != value + 1)
        return 65;
    const r::for_each_result<int, int> moved = r::in_fun_result<conversion, conversion>{{value}, {value + 1}};
    if (moved.in != -value || moved.fun != -value - 1)
        return 66;
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    const int value = seed % 64;
    const int results[] = {heaps_and_permutations(value), extrema(value), merging_and_moving(value),
        partial_order(value), partitions_and_removal(value), range_algorithms(value), result_conversions(value)};
    for (int result : results) {
        if (result != 0)
            return result;
    }
    return 0;
}
}  // namespace asc_stl_test_algorithm::ordering_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_algorithm_support_ordering_boundaries_h
