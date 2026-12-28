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

#ifndef asc_stl_lib_guard_test_cases_asc_std_iterator_support_first_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_iterator_support_first_boundaries_h

#include <asc/std/array>
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "insert_iterator_semantics.h"

namespace asc_stl_test_iterator {
namespace first_boundaries {
namespace s = asc::std;
static_assert(s::bidirectional_iterator<int*> && !s::bidirectional_iterator<void>);
static_assert(s::contiguous_iterator<const int*> && !s::contiguous_iterator<void>);
static_assert(s::is_base_of_v<s::forward_iterator_tag, s::bidirectional_iterator_tag> &&
    !s::is_base_of_v<s::bidirectional_iterator_tag, s::forward_iterator_tag>);
static_assert(s::is_base_of_v<s::random_access_iterator_tag, s::contiguous_iterator_tag> &&
    !s::is_base_of_v<s::contiguous_iterator_tag, s::random_access_iterator_tag>);

asc_stl_lib_api int accessors(int seed)
{
    s::array<int, 0> empty{};
    if (s::begin(empty) != s::end(empty) || s::cbegin(empty) != s::cend(empty) ||
        s::crbegin(empty) != s::crend(empty) || s::data(empty) != empty.data())
        return 1;
    int raw[] = {seed};
    const s::array<int, 1> single{{seed}};
    static_assert(s::is_same_v<decltype(s::cbegin(raw)), const int*>);
    if (s::begin(raw) != raw || s::cbegin(single) != single.data() || s::cend(raw) != raw + 1 ||
        s::crbegin(raw).base() != raw + 1 || *s::crbegin(single) != seed || s::crend(raw).base() != raw ||
        s::data(raw) != raw || s::data(single) != single.data())
        return 2;
    if (s::distance(s::begin(raw), s::end(raw)) != 1 || s::distance(raw + 1, raw) != -1 ||
        s::distance(raw + 1, raw + 1) != 0)
        return 3;
    asc_stl_insert_iterator_test::buffer target{};
    auto back = s::back_inserter(target);
    const int value = seed;
    if (target.size != 2)
        return 4;
    *back++ = value;
    *back = seed + 1;
    return target.size == 4 && target.values[0] == 1 && target.values[1] == 4 && target.values[2] == seed &&
            target.values[3] == seed + 1 ?
        0 :
        5;
}

struct item {
    int value;
};

template <class FirstType, class RawType, class EndType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_counted_steps(FirstType& first, RawType& raw, EndType& end)
{
    using iterator = FirstType;
    if (&(first += 0) != &first || first.count() != 2 || &(first += 2) != &first || first.count() != 0)
        return 5;
    if ((first--).count() != 0 || first.count() != 1 || (--first).base() != raw || first.count() != 2)
        return 6;
    if ((first++).base() != raw || first.count() != 1 || ++first != end)
        return 7;
    if (&(first -= 2) != &first || first.base() != raw || (end - 2).count() != 2)
        return 8;
    return static_cast<iterator&&>(first).base() == raw ? 0 : 9;
}

asc_stl_lib_api int counted_edges(int seed)
{
    item raw[] = {{seed}, {0}};
    using iterator = s::counted_iterator<item*>;
    using read_iterator = s::counted_iterator<const item*>;
    iterator initial;
    if (initial.count() != 0 || initial != s::default_sentinel)
        return 1;
    iterator first(raw, 2);
    read_iterator read;
    if (&(read = first) != &read || read.base() != raw || read.count() != 2 || read.operator->() != raw ||
        (*read).value != seed)
        return 2;
    const iterator begin = first;
    (*first).value = seed + 1;
    if (begin[0].value != seed + 1 || read[1].value != 0)
        return 3;
    auto end = 2 + first;
    if (first + 2 != s::default_sentinel || s::default_sentinel != end || end.count() != 0 || end.base() != raw + 2 ||
        end - first != 2 || first - end != -2 || s::default_sentinel - first != 2 || first - s::default_sentinel != -2)
        return 4;
    return check_counted_steps(first, raw, end);
}

asc_stl_lib_api int common_edges(int seed)
{
    item raw[] = {{seed}};
    using cursor = s::counted_iterator<item*>;
    using read_cursor = s::counted_iterator<const item*>;
    using iterator = s::common_iterator<cursor, s::default_sentinel_t>;
    using read_iterator = s::common_iterator<read_cursor, s::default_sentinel_t>;
    iterator first(cursor(raw, 1));
    const iterator end(s::default_sentinel_t{});
    read_iterator read(first);
    const read_iterator& view = read;
    if (view->value != seed || (*view).value != seed)
        return 1;
    (*first).value += 1;
    if ((*read++).value != seed + 1 || read != end)
        return 2;
    if (&(read = first) != &read || read == end || &(++read) != &read || read != end)
        return 3;
    read = end;
    if (read != end)
        return 4;
    read = first;
    if (read == end || read->value != seed + 1)
        return 5;
    iterator empty(cursor(raw + 1, 0));
    return empty == end ? 0 : 6;
}
}  // namespace first_boundaries

asc_stl_lib_api int check_first_boundaries(int seed)
{
    if (const int status = first_boundaries::accessors(seed))
        return status;
    if (const int status = first_boundaries::counted_edges(seed))
        return 10 + status;
    if (const int status = first_boundaries::common_edges(seed))
        return 20 + status;
    return 0;
}
}  // namespace asc_stl_test_iterator

#endif  // asc_stl_lib_guard_test_cases_asc_std_iterator_support_first_boundaries_h
