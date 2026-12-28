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

#ifndef asc_stl_lib_guard_test_cases_asc_std_iterator_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_iterator_device_checks_h

#include <asc/std/iterator>

#include "adaptors_checks.h"
#include "support/first_boundaries.h"
#include "support/indirect_boundaries.h"
#include "support/move_boundaries.h"
#include "support/reverse_boundaries.h"

namespace asc_stl_test_iterator {
template <class Category>
struct step_cursor {
    using iterator_category = Category;
    using value_type = int;
    using difference_type = asc::std::ptrdiff_t;
    using reference = int&;
    using pointer = int*;

    int* position = nullptr;
    asc_stl_lib_api bool operator==(const step_cursor& other) const
    {
        return position == other.position;
    }
    asc_stl_lib_api bool operator!=(const step_cursor& other) const
    {
        return !(*this == other);
    }
    asc_stl_lib_api pointer operator->() const
    {
        return position;
    }
    asc_stl_lib_api step_cursor operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }
    asc_stl_lib_api step_cursor operator--(int)
    {
        auto previous = *this;
        --*this;
        return previous;
    }
    asc_stl_lib_api reference operator*() const
    {
        return *position;
    }
    asc_stl_lib_api step_cursor& operator++()
    {
        ++position;
        return *this;
    }
    asc_stl_lib_api step_cursor& operator--()
    {
        --position;
        return *this;
    }
};

struct append_log {
    using value_type = int;
    int count = 0;
    int copied = 0;
    int moved = 0;
    asc_stl_lib_api void push_back(const int& value)
    {
        ++count;
        copied = value;
    }
    asc_stl_lib_api void push_back(int&& value)
    {
        ++count;
        moved = value;
    }
};

asc_stl_lib_api bool insertion_boundaries(int seed)
{
    using adaptor = asc::std::back_insert_iterator<append_log>;
    append_log target;
    adaptor output(target);
    const adaptor& read = output;
    if (&*output != &output || &*read != &read || &(++output) != &output)
        return false;
    auto previous = output++;
    if (target.count != 0)
        return false;
    const int left = seed;
    if (&(*previous = left) != &previous || target.count != 1 || target.copied != left)
        return false;
    return &(*output = seed + 1) == &output && target.count == 2 && target.moved == seed + 1;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_reverse_positions(int (&values)[4])
{
    auto reverse = asc::std::make_reverse_iterator(values + 4);
    asc::std::reverse_iterator<const int*> read = reverse;
    if (reverse.operator->() != values + 3 || *reverse++ != 4 || *reverse != 7 || *reverse-- != 7 || *reverse != 4 ||
        reverse[2] != -3 || *(2 + reverse) != -3)
        return 1;
    reverse += 2;
    if (reverse - read != 2 || !(reverse > read && reverse >= read && read < reverse && read <= reverse))
        return 2;
    reverse -= 1;
    read = reverse;
    if (read.base() != values + 3 || *(--reverse) != 4 || *(++reverse) != 7)
        return 3;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_counted_positions(int (&values)[4])
{
    asc::std::counted_iterator<int*> counted(values, 4);
    asc::std::counted_iterator<const int*> const_counted(counted);
    if (counted.operator->() != values || counted.count() != 4 || *counted++ != 9 || *counted != -3 ||
        *counted-- != -3 || *counted != 9)
        return 4;
    counted += 3;
    if (counted - const_counted != 3 || counted - asc::std::default_sentinel != -1 ||
        asc::std::default_sentinel - counted != 1 || (1 + counted) != asc::std::default_sentinel)
        return 5;
    counted -= 2;
    if (counted[2] != 4 || *(++counted) != 7 || *(--counted) != -3)
        return 6;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_advancement(int (&values)[4])
{
    step_cursor<asc::std::forward_iterator_tag> forward{values};
    asc::std::advance(forward, 0);
    if (forward.position != values)
        return 13;
    asc::std::advance(forward, 4);
    step_cursor<asc::std::bidirectional_iterator_tag> backward{values + 4};
    asc::std::advance(backward, -4);
    if (forward.position != values + 4 || backward.position != values)
        return 14;
    int* end = values + 4;
    asc::std::advance(end, 0);
    if (end != values + 4)
        return 13;
    asc::std::advance(end, -4);
    if (end != values)
        return 14;
    int* p = values;
    asc::std::advance(p, 3);
    if (asc::std::prev(p, 2) != values + 1 || asc::std::next(values + 0, 4) != values + 4 ||
        asc::std::distance(p, values + 0) != -3)
        return 8;
    if (asc::std::ranges::advance(p, -8, values + 0) != -5 || p != values ||
        asc::std::ranges::next(p, 7, values + 4) != values + 4)
        return 9;
    return 0;
}

template <class MovedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_move_positions(MovedType& moved, int (&values)[4], int seed)
{
    moved += 3;
    if (moved.operator->() != values + 3 || *moved-- != 4 || *moved != seed)
        return 10;
    moved -= 1;
    if (moved.base() != values + 1 || *(++moved) != seed || *(--moved) != -3 || asc::std::cend(values) != values + 4)
        return 11;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (int result = check_first_boundaries(seed))
        return 40 + result;
    if (int result = indirect_checks::front_boundaries(seed))
        return 60 + result;
    if (int result = reverse_boundaries::check(seed))
        return 110 + result;
    if (int result = check_move_boundaries(seed))
        return 80 + result;
    if (int result = check_adaptors(seed))
        return 20 + result;
    int values[] = {9, -3, seed, 4};
    if (const int failure = check_reverse_positions(values))
        return failure;
    if (const int failure = check_counted_positions(values))
        return failure;
    auto moved = asc::std::make_move_iterator(values);
    if (*moved != 9 || *(moved + 2) != 7 || moved[3] != 4 || (moved + 4) - moved != 4)
        return 7;
    if (!insertion_boundaries(seed))
        return 12;
    if (const int failure = check_advancement(values))
        return failure;
    return check_move_positions(moved, values, seed);
}
}  // namespace asc_stl_test_iterator

#endif  // asc_stl_lib_guard_test_cases_asc_std_iterator_device_checks_h
