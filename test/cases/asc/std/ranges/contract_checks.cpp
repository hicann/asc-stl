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

#include <asc/std/algorithm>
#include <asc/std/cstring>
#include <asc/std/deque>
#include <asc/std/inplace_vector>
#include <asc/std/iterator>
#include <asc/std/map>
#include <asc/std/mdspan>
#include <asc/std/ranges>
#include <asc/std/span>
#include <asc/std/string_view>
#include <asc/std/unordered_map>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <exception>
#include <functional>
#include <limits>
#include <random>
#include <type_traits>

#include "../../../../support/inline_arena_allocator.h"

namespace s = asc::std;
namespace r = asc::std::ranges;
namespace v = asc::std::ranges::views;

struct count_once {
    int* calls;

    operator s::ptrdiff_t() &&
    {
        ++*calls;
        return 2;
    }
};

static_assert(CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED == asc_stl_lib_test_expect_check);
using alloc = asc_stl_test::inline_arena_allocator<s::__arena_pair<const int, int>>;
using ints = asc_stl_test::inline_arena_allocator<int>;
using hashtable = s::unordered_map<int, int, std::hash<int>, std::equal_to<int>, alloc>;
using difference = s::ptrdiff_t;
constexpr auto low = (std::numeric_limits<difference>::min)();
constexpr auto high = (std::numeric_limits<difference>::max)();
using counted = s::counted_iterator<int*>;
using tiny = s::mdspan<int, s::dextents<unsigned char, 1>>;
using scalar = s::layout_stride::mapping<s::extents<int>>;
using one = s::span<int, 1>;
using aligned = s::aligned_accessor<int, alignof(int)>;

#define asc_stl_lib_test_check_invalid(operation)         \
    if (::std::strcmp(operation_name, #operation) == 0) { \
        static_cast<void>(operation);                     \
        return 2;                                         \
    }

int invalid_string_write(const char* operation_name)
{
    char* missing = nullptr;
    const char* cmissing = nullptr;
    char bytes[] = "xy";
    asc_stl_lib_test_check_invalid(s::memchr(cmissing, 1, 1));
    asc_stl_lib_test_check_invalid(s::memchr(missing, 1, 1));
    asc_stl_lib_test_check_invalid(std::invoke(s::memmove, bytes, missing, 1));
    asc_stl_lib_test_check_invalid(s::memcmp(bytes, missing, 1));
    asc_stl_lib_test_check_invalid(std::invoke(s::strcpy, missing, bytes));
    asc_stl_lib_test_check_invalid(std::invoke(s::strncpy, bytes, missing, 1));
    asc_stl_lib_test_check_invalid(s::strcmp(missing, bytes));
    asc_stl_lib_test_check_invalid(s::strncmp(bytes, missing, 1));
    asc_stl_lib_test_check_invalid(std::invoke(s::strcat, bytes, missing));
    asc_stl_lib_test_check_invalid(std::invoke(s::strncat, bytes, missing, 1));
    return 0;
}

int invalid_string_search(const char* operation_name)
{
    char* missing = nullptr;
    const char* cmissing = nullptr;
    char bytes[] = "xy";
    asc_stl_lib_test_check_invalid(s::strlen(missing));
    asc_stl_lib_test_check_invalid(s::strchr(missing, 1));
    asc_stl_lib_test_check_invalid(s::strchr(cmissing, 1));
    asc_stl_lib_test_check_invalid(s::strrchr(missing, 1));
    asc_stl_lib_test_check_invalid(s::strrchr(cmissing, 1));
    asc_stl_lib_test_check_invalid(s::strspn(bytes, missing));
    asc_stl_lib_test_check_invalid(s::strcspn(missing, bytes));
    asc_stl_lib_test_check_invalid(s::strstr(bytes, missing));
    asc_stl_lib_test_check_invalid(s::strpbrk(bytes, missing));
    return 0;
}

int invalid_bounds(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int out[4] = {};
    auto noop = [](int) {};
    auto last = a + 4;
    std::minstd_rand random(1);
    asc_stl_lib_test_check_invalid(s::clamp(1, 2, 0));
    asc_stl_lib_test_check_invalid(s::clamp(1, 0, 2, std::greater<int>{}));
    asc_stl_lib_test_check_invalid(s::shift_left(a, last, -1));
    asc_stl_lib_test_check_invalid(s::shift_right(a, last, -1));
    asc_stl_lib_test_check_invalid(s::push_heap(a, a));
    asc_stl_lib_test_check_invalid(s::push_heap(a, a, std::less<int>{}));
    asc_stl_lib_test_check_invalid(s::for_each_n(a, -1, noop));
    asc_stl_lib_test_check_invalid(r::for_each_n(a, -1, noop));
    asc_stl_lib_test_check_invalid(s::sample(a, last, out, -1, random));
    asc_stl_lib_test_check_invalid(s::lower_bound(last, a, 0));
    asc_stl_lib_test_check_invalid(s::upper_bound(last, a, 0));
    asc_stl_lib_test_check_invalid(s::equal_range(last, a, 0));
    asc_stl_lib_test_check_invalid(s::partition_point(last, a, [](int) { return true; }));
    asc_stl_lib_test_check_invalid(s::copy(last, a, out));
    asc_stl_lib_test_check_invalid(s::copy_backward(last, a, out));
    asc_stl_lib_test_check_invalid(s::move(last, a, out));
    asc_stl_lib_test_check_invalid(s::move_backward(last, a, out));
    return 0;
}

int invalid_ordering(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int out[4] = {};
    auto first = a + 1;
    auto last = a + 4;
    std::minstd_rand random(1);
    asc_stl_lib_test_check_invalid(s::sort(last, a));
    asc_stl_lib_test_check_invalid(s::stable_sort(last, a));
    asc_stl_lib_test_check_invalid(s::partial_sort(first, a, last));
    asc_stl_lib_test_check_invalid(s::partial_sort_copy(a, last, out + 1, out));
    asc_stl_lib_test_check_invalid(s::nth_element(first, a, last));
    asc_stl_lib_test_check_invalid(s::nth_element(a, last, first));
    asc_stl_lib_test_check_invalid(s::make_heap(last, a));
    asc_stl_lib_test_check_invalid(s::sort_heap(last, a));
    asc_stl_lib_test_check_invalid(s::is_heap(last, a));
    asc_stl_lib_test_check_invalid(s::shuffle(last, a, random));
    return 0;
}

int invalid_views(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    s::span<int> view(a);
    s::string_view text("abc");
    auto base = v::all(a);
    auto first = a + 1;
    auto last = a + 4;
    auto repeated_unsigned = v::repeat(4, 2u);
    asc_stl_lib_test_check_invalid(repeated_unsigned.begin() - 1);
    asc_stl_lib_test_check_invalid(repeated_unsigned.begin() + (-1));
    asc_stl_lib_test_check_invalid(r::subrange<int*>(last, first).size());
    asc_stl_lib_test_check_invalid(r::subrange<int*>(last, first, static_cast<s::size_t>(-3)));
    asc_stl_lib_test_check_invalid(v::take(view, -1));
    asc_stl_lib_test_check_invalid(v::drop(text, -1));
    asc_stl_lib_test_check_invalid(view | v::drop(-1));
    asc_stl_lib_test_check_invalid(text | v::take(-1));
    asc_stl_lib_test_check_invalid(r::take_view<decltype(base)>(base, -1));
    asc_stl_lib_test_check_invalid(v::take(v::repeat(1, 2), -1));
    asc_stl_lib_test_check_invalid(v::drop(v::repeat(1, 2), -1));
    asc_stl_lib_test_check_invalid(v::take(v::iota(1, 3), -1));
    asc_stl_lib_test_check_invalid(v::iota(3, 2));
    asc_stl_lib_test_check_invalid(v::counted(a, -1));
    asc_stl_lib_test_check_invalid(v::counted(v::iota(1, 4).begin(), -1));
    return 0;
}

int invalid_access(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int* null = nullptr;
    asc_stl_lib_test_check_invalid(tiny(a, 257));
    asc_stl_lib_test_check_invalid(tiny(a, -1));
    asc_stl_lib_test_check_invalid(scalar{}.stride(0));
    asc_stl_lib_test_check_invalid(tiny(null, 1));
    asc_stl_lib_test_check_invalid(one(null, 1));
    asc_stl_lib_test_check_invalid(s::span<int>(null, 1));
    asc_stl_lib_test_check_invalid(s::default_accessor<int>{}.access(null, 0));
    asc_stl_lib_test_check_invalid(s::default_accessor<int>{}.offset(null, 1));
    asc_stl_lib_test_check_invalid(aligned{}.access(null, 0));
    asc_stl_lib_test_check_invalid(aligned{}.offset(null, 1));
    return 0;
}

int invalid_counted(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    auto first = a + 1;
    auto last = a + 4;
    auto bounded = s::__make_bounded_iter(first, a + 0, last);
    counted it(first, 3);
    asc_stl_lib_test_check_invalid(it + 4);
    asc_stl_lib_test_check_invalid(4 + it);
    asc_stl_lib_test_check_invalid(it - (-4));
    asc_stl_lib_test_check_invalid(it += low);
    asc_stl_lib_test_check_invalid(it -= low);
    asc_stl_lib_test_check_invalid(it -= high);
    asc_stl_lib_test_check_invalid(it - high);
    asc_stl_lib_test_check_invalid(bounded[high]);
    asc_stl_lib_test_check_invalid(bounded[low]);
    return 0;
}

int invalid_common(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    auto first = a + 1;
    auto last = a + 4;
    counted it(first, 3);
    using common = s::common_iterator<counted, s::default_sentinel_t>;
    common cur(it);
    common stop(s::default_sentinel);
    const auto& end = stop;
    asc_stl_lib_test_check_invalid(*stop);
    asc_stl_lib_test_check_invalid(*end);
    asc_stl_lib_test_check_invalid(end.operator->());
    asc_stl_lib_test_check_invalid(++stop);
    asc_stl_lib_test_check_invalid(stop++);
    asc_stl_lib_test_check_invalid(s::iter_swap(end, cur));
    asc_stl_lib_test_check_invalid(s::iter_swap(cur, end));
    asc_stl_lib_test_check_invalid(r::advance(first, 1, a + 0));
    asc_stl_lib_test_check_invalid(r::advance(first, -1, last));
    return 0;
}

int invalid_container(const char* operation_name)
{
    asc_stl_test::inline_arena arena{};
    s::map<int, int, std::less<int>, alloc> ordered{std::less<int>{}, alloc(&arena)};
    hashtable table{alloc(&arena)};
    s::deque<int, ints> deque{ints(&arena)};
    s::deque<int, ints> other{ints(&arena)};
    s::inplace_vector<int, 2> fixed;
    fixed.unchecked_push_back(1);
    int a[] = {1, 2, 3, 4};
    auto last = a + 4;
    asc_stl_lib_test_check_invalid(*ordered.end());
    asc_stl_lib_test_check_invalid(ordered.end().operator->());
    asc_stl_lib_test_check_invalid(++ordered.end());
    asc_stl_lib_test_check_invalid(*table.end());
    asc_stl_lib_test_check_invalid(table.end().operator->());
    asc_stl_lib_test_check_invalid(++table.end());
    asc_stl_lib_test_check_invalid(++deque.end());
    asc_stl_lib_test_check_invalid(--deque.begin());
    asc_stl_lib_test_check_invalid(deque.end() + 1);
    asc_stl_lib_test_check_invalid(deque.begin() - 1);
    asc_stl_lib_test_check_invalid(deque.end() - other.end());
    asc_stl_lib_test_check_invalid(fixed.erase(a));
    asc_stl_lib_test_check_invalid(fixed.erase(a, last));
    return 0;
}

#undef asc_stl_lib_test_check_invalid

int check_large_ranges()
{
    using counter = std::make_unsigned_t<difference>;
    constexpr counter boundary = static_cast<counter>(high) + 1;
    constexpr auto large = v::repeat(4, boundary + 1);
    static_assert(std::is_signed_v<decltype(large.begin() - large.end())>);
    static_assert(*(v::iota(low).begin() - low) == 0);
    static_assert(s::__iota_iterator<counter>(boundary) - s::__iota_iterator<counter>(boundary - 1) == 1);
    static_assert(large.end() - (large.end() - 2) == 2);
    static_assert((large.end() - 2) - large.end() == -2);
    auto full = v::iota(counter(0), boundary + 1);
    if (v::take(large, 1).size() != 1 || v::drop(large, 1).size() != boundary || v::take(full, 1).size() != 1 ||
        v::drop(full, 1).size() != boundary || v::take(v::repeat(2, s::unreachable_sentinel), 1).size() != 1)
        return 15;
    return 0;
}

int check_strings_and_clamp()
{
    char bytes[] = "xy";
    auto repeated_unsigned = v::repeat(4, 2u);
    if (s::memcmp(bytes, bytes, 0) != 0 || s::strchr(bytes, 'q') != nullptr ||
        std::invoke(s::memmove, bytes + 1, bytes, 1) != bytes + 1 || bytes[1] != 'x' ||
        s::clamp(1, 2, 0, std::greater<int>{}) != 1 || s::clamp(2, 1, 1) != 1 || *(repeated_unsigned.end() - 1) != 4 ||
        (repeated_unsigned.end() + (-2)) != repeated_unsigned.begin())
        return 14;
    return 0;
}

int check_views()
{
    int a[] = {1, 2, 3, 4};
    s::span<int> view(a);
    s::string_view text("abc");
    int* null = nullptr;
    int calls = 0;
    auto prefix = v::take(v::iota(5u, 9u), count_once{&calls});
    static_assert(std::is_same_v<decltype(prefix), r::iota_view<unsigned, unsigned>>);
    if (calls != 1 || prefix.size() != 2 || *prefix.begin() != 5 || prefix[1] != 6)
        return 4;
    auto wide = v::iota(-1000000000, 2000000000);
    if constexpr (sizeof(difference) > 4) {
        if (wide.end() - wide.begin() != 3000000000LL || wide.begin() - wide.end() != -3000000000LL)
            return 5;
    }
    auto repeated = v::repeat(7, 5u);
    if (v::drop(repeated, 1).size() != 4 || v::take(repeated, 1).size() != 1 ||
        v::drop(view, count_once{&calls}).size() != 2 || calls != 2 || !v::take(view, 0).empty() ||
        !v::drop(text, 9).empty() || !v::counted(null, 0).empty() || !tiny(null, 0).empty() ||
        !s::span<int>(null, 0).empty() || s::default_accessor<int>{}.offset(null, 0) != null)
        return 6;
    return 0;
}

int check_iterators()
{
    int a[] = {1, 2, 3, 4};
    auto first = a + 1;
    auto last = a + 4;
    auto bounded = s::__make_bounded_iter(first, a + 0, last);
    counted it(first, 3);
    using common = s::common_iterator<counted, s::default_sentinel_t>;
    common cur(it);
    common stop(s::default_sentinel);
    const auto& end = stop;
    if (bounded[-1] != 1 || it[-1] != 1 || (it + 3).count() != 0 || (it - 1).count() != 4 || *cur != 2 || cur == stop ||
        end - cur != 3 || end != stop || r::advance(first, 0, a + 0) != 0 || first != a + 1)
        return 7;
    return 0;
}

int check_containers()
{
    asc_stl_test::inline_arena arena{};
    s::deque<int, ints> deque{ints(&arena)};
    s::inplace_vector<int, 2> fixed;
    fixed.unchecked_push_back(1);
    deque.push_front(5);
    if (*(deque.end() - 1) != 5 || deque.begin() + 1 != deque.end() || deque.end() - deque.begin() != 1 ||
        fixed.erase(fixed.end(), fixed.end()) != fixed.end())
        return 8;
    return 0;
}

int check_algorithms()
{
    int a[] = {1, 2, 3, 4};
    int out[4] = {};
    auto first = a + 1;
    auto last = a + 4;
    auto noop = [](int) {};
    std::minstd_rand random(1);
    if (s::shift_left(a, last, 0) != last || s::shift_right(a, last, 0) != a || s::for_each_n(a, 0, noop) != a ||
        r::for_each_n(a, 0, noop).in != a || s::copy_n(a, -1, out) != out || s::fill_n(out, -1, 5) != out ||
        s::sample(a, last, out, 0, random) != out)
        return 9;
    s::push_heap(a, first);
    s::nth_element(a, last, last);
    if (s::copy(a, last, counted(out, 4)).count() != 0 || s::move(a, last, counted(out, 4)).count() != 0 ||
        s::copy_backward(a, last, counted(out + 4, 0)).count() != 4 ||
        s::move_backward(a, last, counted(out + 4, 0)).count() != 4 || out[0] != 1 || out[3] != 4)
        return 10;
    const auto accept_all = [](int) { return true; };
    if (s::stable_partition(a, a, accept_all) != a || s::stable_partition(a, last, accept_all) != last)
        return 11;
    return 0;
}

int check_storage(bool exhausted)
{
    asc_stl_test::inline_arena arena{};
    hashtable table{alloc(&arena)};
    if (!table.insert(hashtable::value_type{3, 8}).second)
        return 12;
    arena.offset = sizeof(arena.bytes);
    auto duplicate = table.insert(hashtable::value_type{3, 9});
    auto failed = table.insert(hashtable::value_type{4, 3});
    if (duplicate.second || duplicate.first == table.end() || duplicate.first->second != 8 || failed.second ||
        failed.first != table.end() || table.size() != 1 || table[3] != 8)
        return 13;
    if (exhausted) {
        std::set_terminate([]() { std::_Exit(83); });
        return table[4];
    }
    return 0;
}

int main(int argc, char** argv)
{
    if (asc_stl_lib_test_expect_check && argc > 1 && ::std::strcmp(argv[1], "--exhausted") != 0) {
        for (auto check : {invalid_string_write, invalid_string_search, invalid_bounds, invalid_ordering, invalid_views,
                 invalid_access, invalid_counted, invalid_common, invalid_container}) {
            if (int result = check(argv[1]))
                return result;
        }
        return 3;
    }
    for (auto check : {check_large_ranges, check_strings_and_clamp, check_views, check_iterators, check_containers,
             check_algorithms}) {
        if (int result = check())
            return result;
    }
    return check_storage(argc > 1);
}
