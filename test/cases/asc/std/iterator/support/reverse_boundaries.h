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

#ifndef asc_stl_lib_guard_test_cases_asc_std_iterator_support_reverse_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_iterator_support_reverse_boundaries_h

#include <asc/std/array>
#include <asc/std/iterator>
#include <asc/std/type_traits>

namespace asc_stl_test_iterator::reverse_boundaries {
namespace s = ::asc::std;
struct projection {
    asc_stl_lib_api const short& operator()(const short& x) const
    {
        return x;
    }
};
template <class T, class = void>
struct usable_projection : s::false_type {};
template <class T>
struct usable_projection<T, s::void_t<typename T::value_type>> : s::true_type {};

asc_stl_lib_api void check_reverse_traits()
{
    using projected = s::projected<const short*, projection>;
    static_assert(
        s::is_same_v<projected::value_type, short> && s::is_same_v<decltype(*s::declval<projected&>()), const short&>);
    static_assert(!usable_projection<s::projected<int*, void*>>::value);
    static_assert(s::random_access_iterator<const int*> && !s::random_access_iterator<int>);
    static_assert(s::is_base_of_v<s::bidirectional_iterator_tag, s::random_access_iterator_tag> &&
        !s::is_base_of_v<s::random_access_iterator_tag, s::bidirectional_iterator_tag>);
    static_assert(s::sentinel_for<const int*, int*> && !s::sentinel_for<int, int*>);
    static_assert(s::sized_sentinel_for<const int*, int*> && !s::sized_sentinel_for<s::unreachable_sentinel_t, int*>);
    static_assert(s::sortable<int*> && !s::sortable<const int*>);
    static_assert(s::weakly_incrementable<int*> && !s::weakly_incrementable<int* const>);
}

template <class DataType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_reverse_access(DataType& data, int seed)
{
    using writable = s::reverse_iterator<int*>;
    using readonly = s::reverse_iterator<const int*>;
    static_assert(!s::is_constructible_v<writable, readonly> && !s::is_assignable_v<writable&, readonly>);
    readonly observed{};
    auto first = s::rbegin(data);
    auto stop = s::rend(data);
    if (observed.base() != nullptr || first.base() != data + 2 || stop.base() != data ||
        &(observed = first) != &observed || observed.base() != first.base())
        return 3;
    if (first.operator->() != data + 1 || &*first != data + 1 || &stop[-1] != data || stop[-1] != seed)
        return 4;
    if (first + 0 != first || 2 + first != stop || stop - first != 2 || first - stop != -2 || stop - 2 != first)
        return 5;
    return 0;
}

template <class DataType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_reverse_cursor(DataType& data)
{
    auto first = s::rbegin(data);
    auto stop = s::rend(data);
    auto cursor = first;
    if (&(cursor += 2) != &cursor || cursor != stop || &(cursor += -2) != &cursor || cursor != first ||
        &(cursor -= -2) != &cursor || cursor != stop || &(cursor -= 2) != &cursor || cursor != first)
        return 6;
    if ((cursor++).base() != data + 2 || cursor.base() != data + 1 || &(++cursor) != &cursor || cursor != stop ||
        (cursor--).base() != data || cursor.base() != data + 1 || &(--cursor) != &cursor || cursor != first)
        return 7;
    return 0;
}

template <class DataType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_reverse_sentinels(DataType& data)
{
    s::move_sentinel<const int*> end;
    const s::move_sentinel<int*> mutable_end{data + 2};
    static_assert(!s::is_assignable_v<s::move_sentinel<int*>&, s::move_sentinel<const int*>>);
    if (&(end = mutable_end) != &end || end.base() != data + 2)
        return 8;
    const s::unreachable_sentinel_t bound{};
    int* end_pointer = data + 2;
    if (s::unreachable_sentinel == end_pointer || end_pointer == bound || !(bound != end_pointer))
        return 9;
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    static_assert(s::output_iterator<int*, int> && !s::output_iterator<const int*, int>);
    static_assert(!s::is_base_of_v<s::input_iterator_tag, s::output_iterator_tag>);
    static_assert(s::permutable<int*> && !s::permutable<const int*>);
    check_reverse_traits();
    int data[] = {seed, seed + 1};
    s::array<int, 0> empty{};
    if (s::rbegin(empty) != s::rend(empty) || s::size(empty) != 0 || s::ssize(empty) != 0)
        return 1;
    if (s::size(data) != 2 || s::ssize(data) != 2 || s::next(data + 2, 0) != data + 2 ||
        s::next(data + 2, -2) != data || s::prev(data, -2) != data + 2 || s::prev(data, 0) != data)
        return 2;
    static_assert(s::is_signed_v<decltype(s::ssize(data))>);
    if (const int failure = check_reverse_access(data, seed))
        return failure;
    if (const int failure = check_reverse_cursor(data))
        return failure;
    return check_reverse_sentinels(data);
}
}  // namespace asc_stl_test_iterator::reverse_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_iterator_support_reverse_boundaries_h
