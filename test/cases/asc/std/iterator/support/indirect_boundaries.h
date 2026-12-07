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

#pragma once

#include <asc/std/iterator>
#include <asc/std/concepts>
#include <asc/std/type_traits>

namespace asc_stl_test_iterator {
namespace indirect_checks {
namespace s = ::asc::std;
struct tag {};
using cmp = bool (*)(int, int);
using visit = void (*)(int);
using test = bool (*)(int);

static_assert(s::forward_iterator<const int*> && !s::forward_iterator<int>);
static_assert(s::is_base_of_v<s::input_iterator_tag, s::forward_iterator_tag> &&
    !s::is_base_of_v<s::forward_iterator_tag, s::input_iterator_tag>);
static_assert(s::incrementable<int*> && s::incrementable<const int*> && !s::incrementable<int* const>);
static_assert(s::is_same_v<typename s::incrementable_traits<const int*>::difference_type, s::ptrdiff_t>);
static_assert(s::is_same_v<typename s::incrementable_traits<const short>::difference_type, int>);
static_assert(s::indirect_binary_predicate<cmp, int*, const int*> && !s::indirect_binary_predicate<visit, int*, int*>);
static_assert(
    s::indirect_equivalence_relation<cmp, const int*, int*> && !s::indirect_equivalence_relation<cmp, int*, tag*>);
static_assert(
    s::indirect_strict_weak_order<cmp, int*, const int*> && !s::indirect_strict_weak_order<visit, int*, int*>);
static_assert(s::indirect_unary_predicate<test, const int*> && !s::indirect_unary_predicate<visit, int*>);
static_assert(s::indirectly_comparable<int*, const int*, cmp> && !s::indirectly_comparable<tag*, int*, cmp>);
static_assert(s::indirectly_copyable<const int*, int*> && !s::indirectly_copyable<int*, const int*>);
static_assert(s::indirectly_copyable_storable<const int*, int*> && !s::indirectly_copyable_storable<int*, const int*>);
static_assert(s::indirectly_movable<int*, int*> && !s::indirectly_movable<int*, const int*>);
static_assert(s::indirectly_movable_storable<int*, int*> && !s::indirectly_movable_storable<int*, const int*>);
static_assert(s::indirectly_readable<const int*> && !s::indirectly_readable<void>);
static_assert(s::is_same_v<typename s::indirectly_readable_traits<const int*>::value_type, int>);
static_assert(s::is_same_v<typename s::indirectly_readable_traits<const short[2]>::value_type, short>);
static_assert(
    s::indirectly_regular_unary_invocable<visit, const int*> && !s::indirectly_regular_unary_invocable<visit, tag*>);
static_assert(s::indirectly_swappable<int*, int*> && !s::indirectly_swappable<int*, const int*>);
static_assert(s::indirectly_unary_invocable<visit, int*> && !s::indirectly_unary_invocable<cmp, int*>);
static_assert(s::indirectly_writable<int*, short> && !s::indirectly_writable<const int*, int>);
static_assert(s::input_iterator<const int*> && !s::input_iterator<int>);
static_assert(s::is_base_of_v<s::input_iterator_tag, s::bidirectional_iterator_tag> &&
    !s::is_base_of_v<s::input_iterator_tag, s::output_iterator_tag>);
static_assert(s::input_or_output_iterator<int*> && !s::input_or_output_iterator<int* const>);

struct front_log {
    using value_type = int;
    int size = 0;
    int values[2]{};
    CANN_ASC_STL_API void push_front(const int& value)
    {
        values[size++] = value;
    }
    CANN_ASC_STL_API void push_front(int&& value)
    {
        values[size++] = -value;
    }
    CANN_ASC_STL_API constexpr bool empty() const
    {
        return size == 0;
    }
    CANN_ASC_STL_API int* end()
    {
        return values + size;
    }
};

CANN_ASC_STL_API int front_boundaries(int seed)
{
    front_log target;
    if (!s::empty(target) || s::end(target) != target.values)
        return 1;
    s::front_insert_iterator<front_log> out(target);
    if (&*out != &out || &**out != &out || &(++out) != &out)
        return 2;
    auto old = out++;
    const int value = seed;
    if (!s::empty(target) || &(*old = value) != &old || target.size != 1 || target.values[0] != seed)
        return 3;
    auto front = s::front_inserter(target);
    if (&(*front = seed + 1) != &front || target.values[1] != -seed - 1 || s::empty(target) ||
        s::end(target) != target.values + 2)
        return 4;
    return 0;
}
}  // namespace indirect_checks
}  // namespace asc_stl_test_iterator
