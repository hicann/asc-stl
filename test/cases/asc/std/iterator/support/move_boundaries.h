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

#ifndef asc_stl_lib_guard_test_cases_asc_std_iterator_support_move_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_iterator_support_move_boundaries_h

#include <asc/std/iterator>
#include <asc/std/type_traits>
#include <asc/std/utility>

#include "insert_iterator_semantics.h"

namespace asc_stl_test_iterator {
namespace move_boundaries {
namespace s = ::asc::std;

struct insertion_log : asc_stl_insert_iterator_test::buffer {
    int copied = 0;
    int moved = 0;

    CANN_ASC_STL_API iterator insert(iterator position, const int& value)
    {
        ++copied;
        return buffer::insert(position, value);
    }
    CANN_ASC_STL_API iterator insert(iterator position, int&& value)
    {
        ++moved;
        return buffer::insert(position, value);
    }
};

CANN_ASC_STL_API bool insert_at_limits(int seed)
{
    insertion_log target;
    target.size = 0;
    auto output = s::inserter(target, target.end());
    if (&*output != &output || &(++output) != &output || &output++ != &output || target.size != 0)
        return false;
    const int first = seed;
    if (&(*output = first) != &output || &(*output = seed + 1) != &output)
        return false;
    s::insert_iterator<insertion_log> at_start(target, target.begin());
    *at_start++ = seed - 1;
    return target.size == 3 && target.copied == 1 && target.moved == 2 && target.values[0] == seed - 1 &&
        target.values[1] == seed && target.values[2] == seed + 1;
}

struct proxy_cursor {
    short value;
    CANN_ASC_STL_API int operator*() const
    {
        return value;
    }
    CANN_ASC_STL_API friend short iter_move(proxy_cursor cursor)
    {
        return static_cast<short>(-cursor.value);
    }
};

struct custom_move_cursor {
    using value_type = int;
    using difference_type = s::ptrdiff_t;
    using pointer = int*;
    using reference = int&;
    using iterator_category = s::bidirectional_iterator_tag;
    int* p = nullptr;
    int* n = nullptr;
    CANN_ASC_STL_API int& operator*() const noexcept
    {
        return *p;
    }
    CANN_ASC_STL_API custom_move_cursor& operator++() noexcept
    {
        ++p;
        return *this;
    }
    CANN_ASC_STL_API custom_move_cursor& operator--() noexcept
    {
        --p;
        return *this;
    }
    CANN_ASC_STL_API custom_move_cursor operator++(int) noexcept
    {
        auto t = *this;
        ++*this;
        return t;
    }
    CANN_ASC_STL_API custom_move_cursor operator--(int) noexcept
    {
        auto t = *this;
        --*this;
        return t;
    }
    friend CANN_ASC_STL_API bool operator==(custom_move_cursor a, custom_move_cursor b) noexcept
    {
        return a.p == b.p;
    }
    friend CANN_ASC_STL_API bool operator!=(custom_move_cursor a, custom_move_cursor b) noexcept
    {
        return a.p != b.p;
    }
    friend CANN_ASC_STL_API int iter_move(const custom_move_cursor& a) noexcept
    {
        ++*a.n;
        return *a.p;
    }
};

struct by_value_cursor {
    int value;
    CANN_ASC_STL_API int operator*() const
    {
        return value;
    }
};

template <class T, class = void>
struct traits_have_value : s::false_type {};
template <class T>
struct traits_have_value<T, s::void_t<typename s::iterator_traits<T>::value_type>> : s::true_type {};

CANN_ASC_STL_API bool movement(int seed)
{
    using minimal = s::iterator<s::input_iterator_tag, short>;
    using custom = s::iterator<s::output_iterator_tag, int, short, const int*, const int&>;
    static_assert(s::is_same_v<minimal::difference_type, s::ptrdiff_t> && s::is_same_v<minimal::reference, short&>);
    static_assert(s::is_same_v<custom::difference_type, short> && s::is_same_v<custom::pointer, const int*>);
    using traits = s::iterator_traits<const int*>;
    static_assert(!traits_have_value<int>::value);
    static_assert(s::is_same_v<traits::difference_type, s::ptrdiff_t>);
    static_assert(s::is_same_v<traits::iterator_category, s::random_access_iterator_tag>);
    static_assert(s::is_same_v<traits::pointer, const int*>);
    static_assert(s::is_same_v<traits::reference, const int&>);
    static_assert(s::is_same_v<traits::value_type, int>);
    static_assert(s::mergeable<const int*, int*, int*> && !s::mergeable<int*, int*, const int*>);
    static_assert(s::is_same_v<s::iter_rvalue_reference_t<const int*>, const int&&>);
    static_assert(s::is_same_v<s::iter_rvalue_reference_t<proxy_cursor>, short>);
    int data[] = {seed};
    int&& reference = s::iter_move(data + 0);
    if (&reference != data || s::iter_move(proxy_cursor{3}) != -3 || s::iter_move(by_value_cursor{4}) != 4)
        return false;

    int calls = 0;
    custom_move_cursor start{data, &calls};
    s::counted_iterator<custom_move_cursor> counted(start, 1);
    s::reverse_iterator<custom_move_cursor> reverse(custom_move_cursor{data + 1, &calls});
    s::common_iterator<custom_move_cursor, s::unreachable_sentinel_t> common(start);
    static_assert(s::is_same_v<decltype(s::iter_move(counted)), int> && noexcept(s::iter_move(counted)));
    static_assert(s::is_same_v<decltype(s::iter_move(reverse)), int> && noexcept(s::iter_move(reverse)));
    static_assert(s::is_same_v<decltype(s::iter_move(common)), int> && noexcept(s::iter_move(common)));
    if (s::iter_move(counted) != seed || calls != 1 || s::iter_move(reverse) != seed || calls != 2 ||
        s::iter_move(common) != seed || calls != 3)
        return false;

    using iterator = s::move_iterator<int*>;
    using const_iterator = s::move_iterator<const int*>;
    using sentinel = s::move_sentinel<int*>;
    using const_sentinel = s::move_sentinel<const int*>;
    static_assert(!s::is_constructible_v<iterator, const_iterator> && !s::is_assignable_v<iterator&, const_iterator>);
    static_assert(!s::is_constructible_v<sentinel, const_sentinel>);
    static_assert(s::is_same_v<decltype(s::declval<const iterator&>().base()), int* const&>);
    static_assert(s::is_same_v<decltype(s::declval<iterator&&>().base()), int*>);
    const iterator empty{};
    if (empty.base() != nullptr || sentinel{}.base() != nullptr)
        return false;
    auto it = s::make_move_iterator(data + 0);
    const auto end = s::make_move_iterator(data + 1);
    const_sentinel limit{sentinel{data + 1}};
    if (limit.base() != data + 1 || it == limit || end != limit || end - limit != 0 || limit - it != 1)
        return false;
    const auto reverse_end = s::make_reverse_iterator(data + 0);
    const auto reverse_begin = s::make_reverse_iterator(data + 1);
    if (reverse_end - reverse_begin != 1 || *reverse_begin != seed || (reverse_begin + 1) != reverse_end)
        return false;
    int&& last = end[-1];
    last = seed - 1;
    int&& first = *it;
    if (&last != data || &first != data || first != seed - 1 || it.operator->() != data)
        return false;
    if ((it + 0) != it || (1 + it) != end || (it - end) != -1 || (end - 1) != it)
        return false;
    if (it++ == limit || it != limit || !(it-- == limit) || it == limit)
        return false;
    if (&(++it) != &it || it != limit || &(--it) != &it || it == limit)
        return false;
    if (&(it -= -1) != &it || it != limit || &(it += -1) != &it || it.base() != data)
        return false;
    const_iterator observed(end);
    if (&(observed = it) != &observed || observed.base() != data || s::move(it).base() != data)
        return false;
    return true;
}
}  // namespace move_boundaries

CANN_ASC_STL_API int check_move_boundaries(int seed)
{
    if (!move_boundaries::insert_at_limits(seed))
        return 1;
    return move_boundaries::movement(seed) ? 0 : 2;
}
}  // namespace asc_stl_test_iterator

#endif  // asc_stl_lib_guard_test_cases_asc_std_iterator_support_move_boundaries_h
