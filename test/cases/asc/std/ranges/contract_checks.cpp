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

static_assert(CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED == EXPECT_CHECK);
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

#define CHECK_INVALID(operation)                          \
    if (::std::strcmp(operation_name, #operation) == 0) { \
        static_cast<void>(operation);                     \
        return 2;                                         \
    }

int invalid_string_write(const char* operation_name)
{
    char* missing = nullptr;
    const char* cmissing = nullptr;
    char bytes[] = "xy";
    CHECK_INVALID(s::memchr(cmissing, 1, 1))
    CHECK_INVALID(s::memchr(missing, 1, 1))
    CHECK_INVALID(std::invoke(s::memmove, bytes, missing, 1))
    CHECK_INVALID(s::memcmp(bytes, missing, 1))
    CHECK_INVALID(std::invoke(s::strcpy, missing, bytes))
    CHECK_INVALID(std::invoke(s::strncpy, bytes, missing, 1))
    CHECK_INVALID(s::strcmp(missing, bytes))
    CHECK_INVALID(s::strncmp(bytes, missing, 1))
    CHECK_INVALID(std::invoke(s::strcat, bytes, missing))
    CHECK_INVALID(std::invoke(s::strncat, bytes, missing, 1))
    return 0;
}

int invalid_string_search(const char* operation_name)
{
    char* missing = nullptr;
    const char* cmissing = nullptr;
    char bytes[] = "xy";
    CHECK_INVALID(s::strlen(missing))
    CHECK_INVALID(s::strchr(missing, 1))
    CHECK_INVALID(s::strchr(cmissing, 1))
    CHECK_INVALID(s::strrchr(missing, 1))
    CHECK_INVALID(s::strrchr(cmissing, 1))
    CHECK_INVALID(s::strspn(bytes, missing))
    CHECK_INVALID(s::strcspn(missing, bytes))
    CHECK_INVALID(s::strstr(bytes, missing))
    CHECK_INVALID(s::strpbrk(bytes, missing))
    return 0;
}

int invalid_bounds(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int out[4] = {};
    auto noop = [](int) {};
    auto last = a + 4;
    std::minstd_rand random(1);
    CHECK_INVALID(s::clamp(1, 2, 0))
    CHECK_INVALID(s::clamp(1, 0, 2, std::greater<int>{}))
    CHECK_INVALID(s::shift_left(a, last, -1))
    CHECK_INVALID(s::shift_right(a, last, -1))
    CHECK_INVALID(s::push_heap(a, a))
    CHECK_INVALID(s::push_heap(a, a, std::less<int>{}))
    CHECK_INVALID(s::for_each_n(a, -1, noop))
    CHECK_INVALID(r::for_each_n(a, -1, noop))
    CHECK_INVALID(s::sample(a, last, out, -1, random))
    CHECK_INVALID(s::lower_bound(last, a, 0))
    CHECK_INVALID(s::upper_bound(last, a, 0))
    CHECK_INVALID(s::equal_range(last, a, 0))
    CHECK_INVALID(s::partition_point(last, a, [](int) { return true; }))
    CHECK_INVALID(s::copy(last, a, out))
    CHECK_INVALID(s::copy_backward(last, a, out))
    CHECK_INVALID(s::move(last, a, out))
    CHECK_INVALID(s::move_backward(last, a, out))
    return 0;
}

int invalid_ordering(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int out[4] = {};
    auto first = a + 1;
    auto last = a + 4;
    std::minstd_rand random(1);
    CHECK_INVALID(s::sort(last, a))
    CHECK_INVALID(s::stable_sort(last, a))
    CHECK_INVALID(s::partial_sort(first, a, last))
    CHECK_INVALID(s::partial_sort_copy(a, last, out + 1, out))
    CHECK_INVALID(s::nth_element(first, a, last))
    CHECK_INVALID(s::nth_element(a, last, first))
    CHECK_INVALID(s::make_heap(last, a))
    CHECK_INVALID(s::sort_heap(last, a))
    CHECK_INVALID(s::is_heap(last, a))
    CHECK_INVALID(s::shuffle(last, a, random))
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
    CHECK_INVALID(repeated_unsigned.begin() - 1)
    CHECK_INVALID(repeated_unsigned.begin() + (-1))
    CHECK_INVALID(r::subrange<int*>(last, first).size())
    CHECK_INVALID(r::subrange<int*>(last, first, static_cast<s::size_t>(-3)))
    CHECK_INVALID(v::take(view, -1))
    CHECK_INVALID(v::drop(text, -1))
    CHECK_INVALID(view | v::drop(-1))
    CHECK_INVALID(text | v::take(-1))
    CHECK_INVALID(r::take_view<decltype(base)>(base, -1))
    CHECK_INVALID(v::take(v::repeat(1, 2), -1))
    CHECK_INVALID(v::drop(v::repeat(1, 2), -1))
    CHECK_INVALID(v::take(v::iota(1, 3), -1))
    CHECK_INVALID(v::iota(3, 2))
    CHECK_INVALID(v::counted(a, -1))
    CHECK_INVALID(v::counted(v::iota(1, 4).begin(), -1))
    return 0;
}

int invalid_access(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    int* null = nullptr;
    CHECK_INVALID(tiny(a, 257))
    CHECK_INVALID(tiny(a, -1))
    CHECK_INVALID(scalar{}.stride(0))
    CHECK_INVALID(tiny(null, 1))
    CHECK_INVALID(one(null, 1))
    CHECK_INVALID(s::span<int>(null, 1))
    CHECK_INVALID(s::default_accessor<int>{}.access(null, 0))
    CHECK_INVALID(s::default_accessor<int>{}.offset(null, 1))
    CHECK_INVALID(aligned{}.access(null, 0))
    CHECK_INVALID(aligned{}.offset(null, 1))
    return 0;
}

int invalid_counted(const char* operation_name)
{
    int a[] = {1, 2, 3, 4};
    auto first = a + 1;
    auto last = a + 4;
    auto bounded = s::__make_bounded_iter(first, a + 0, last);
    counted it(first, 3);
    CHECK_INVALID(it + 4)
    CHECK_INVALID(4 + it)
    CHECK_INVALID(it - (-4))
    CHECK_INVALID(it += low)
    CHECK_INVALID(it -= low)
    CHECK_INVALID(it -= high)
    CHECK_INVALID(it - high)
    CHECK_INVALID(bounded[high])
    CHECK_INVALID(bounded[low])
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
    CHECK_INVALID(*stop)
    CHECK_INVALID(*end)
    CHECK_INVALID(end.operator->())
    CHECK_INVALID(++stop)
    CHECK_INVALID(stop++)
    CHECK_INVALID(s::iter_swap(end, cur))
    CHECK_INVALID(s::iter_swap(cur, end))
    CHECK_INVALID(r::advance(first, 1, a + 0))
    CHECK_INVALID(r::advance(first, -1, last))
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
    CHECK_INVALID(*ordered.end())
    CHECK_INVALID(ordered.end().operator->())
    CHECK_INVALID(++ordered.end())
    CHECK_INVALID(*table.end())
    CHECK_INVALID(table.end().operator->())
    CHECK_INVALID(++table.end())
    CHECK_INVALID(++deque.end())
    CHECK_INVALID(--deque.begin())
    CHECK_INVALID(deque.end() + 1)
    CHECK_INVALID(deque.begin() - 1)
    CHECK_INVALID(deque.end() - other.end())
    CHECK_INVALID(fixed.erase(a))
    CHECK_INVALID(fixed.erase(a, last))
    return 0;
}

#undef CHECK_INVALID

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
    if (EXPECT_CHECK && argc > 1 && ::std::strcmp(argv[1], "--exhausted") != 0) {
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
