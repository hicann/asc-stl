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

#ifndef asc_stl_lib_guard_test_cases_asc_std_iterator_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_iterator_simd_checks_h

#include <asc/std/iterator>
#include <asc/std/type_traits>

namespace asc_stl_test_iterator {
struct destination {
    using value_type = short;
    using iterator = short*;
};
struct choose_reference {
    asc_stl_lib_api const short& operator()(const short& value) const
    {
        return value;
    }
};
struct unsized_end {
    const short* end;
    friend asc_stl_lib_api bool operator==(unsized_end s, const short* p)
    {
        return s.end == p;
    }
    friend asc_stl_lib_api bool operator==(const short* p, unsized_end s)
    {
        return s == p;
    }
    friend asc_stl_lib_api bool operator!=(unsized_end s, const short* p)
    {
        return !(s == p);
    }
    friend asc_stl_lib_api bool operator!=(const short* p, unsized_end s)
    {
        return !(s == p);
    }
    friend asc_stl_lib_api asc::std::ptrdiff_t operator-(unsized_end s, const short* p)
    {
        return s.end - p;
    }
    friend asc_stl_lib_api asc::std::ptrdiff_t operator-(const short* p, unsized_end s)
    {
        return p - s.end;
    }
};
}  // namespace asc_stl_test_iterator

namespace asc::std {
template <>
inline constexpr bool disable_sized_sentinel_for<asc_stl_test_iterator::unsized_end, const short*> = true;
}

namespace asc_stl_test_iterator {
asc_stl_lib_api void check_iterator_associated_types()
{
    namespace s = asc::std;
#if asc_stl_lib_detail_has_cxx20()
    using output_difference = s::ptrdiff_t;
#else
    using output_difference = void;
#endif
    using back = s::back_insert_iterator<destination>;
    using front = s::front_insert_iterator<destination>;
    using insert = s::insert_iterator<destination>;
    using counted = s::counted_iterator<const short*>;
    static_assert(s::is_same_v<back::container_type, destination>);
    static_assert(s::is_same_v<back::difference_type, output_difference>);
    static_assert(s::is_same_v<back::iterator_category, s::output_iterator_tag>);
    static_assert(s::is_same_v<back::pointer, void>);
    static_assert(s::is_same_v<back::reference, void>);
    static_assert(s::is_same_v<back::value_type, void>);
    static_assert(s::is_same_v<counted::difference_type, s::ptrdiff_t>);
    static_assert(s::is_same_v<counted::iterator_type, const short*>);
    static_assert(s::disable_sized_sentinel_for<unsized_end, const short*> &&
        !s::sized_sentinel_for<unsized_end, const short*> && s::sized_sentinel_for<const short*, const short*>);
    static_assert(s::is_same_v<front::container_type, destination>);
    static_assert(s::is_same_v<front::difference_type, output_difference>);
    static_assert(s::is_same_v<front::iterator_category, s::output_iterator_tag>);
    static_assert(s::is_same_v<front::pointer, void>);
    static_assert(s::is_same_v<front::reference, void>);
    static_assert(s::is_same_v<front::value_type, void>);
    static_assert(s::is_same_v<s::indirect_result_t<choose_reference, const short*>, const short&>);
    static_assert(s::is_same_v<insert::container_type, destination>);
    static_assert(s::is_same_v<insert::difference_type, output_difference>);
    static_assert(s::is_same_v<insert::iterator_category, s::output_iterator_tag>);
    static_assert(s::is_same_v<insert::pointer, void>);
    static_assert(s::is_same_v<insert::reference, void>);
    static_assert(s::is_same_v<insert::value_type, void>);
}

asc_stl_lib_api void check_iterator_traits()
{
    namespace s = asc::std;
    using legacy = s::iterator<s::forward_iterator_tag, short, long, const short*, const short&>;
    using move_type = s::move_iterator<const short*>;
    using reverse = s::reverse_iterator<const short*>;
    static_assert(s::is_same_v<s::iter_common_reference_t<const short*>, const short&>);
    static_assert(s::is_same_v<s::iter_difference_t<const short*>, s::ptrdiff_t>);
    static_assert(s::is_same_v<s::iter_reference_t<const short*>, const short&>);
    static_assert(s::is_same_v<s::iter_value_t<const short*>, short>);
    static_assert(s::is_same_v<legacy::difference_type, long>);
    static_assert(s::is_same_v<legacy::iterator_category, s::forward_iterator_tag>);
    static_assert(s::is_same_v<legacy::pointer, const short*>);
    static_assert(s::is_same_v<legacy::reference, const short&>);
    static_assert(s::is_same_v<legacy::value_type, short>);
    static_assert(s::is_same_v<s::iterator_traits<const short*>::iterator_concept, s::contiguous_iterator_tag>);
    static_assert(s::is_same_v<move_type::difference_type, s::ptrdiff_t>);
    static_assert(s::is_same_v<move_type::iterator_concept, s::random_access_iterator_tag>);
    static_assert(s::is_same_v<move_type::iterator_type, const short*>);
    static_assert(s::is_same_v<move_type::pointer, const short*>);
    static_assert(s::is_same_v<move_type::reference, const short&&>);
    static_assert(s::is_same_v<move_type::value_type, short>);
    static_assert(s::is_same_v<reverse::difference_type, s::ptrdiff_t>);
    static_assert(s::is_same_v<reverse::iterator_category, s::random_access_iterator_tag>);
    static_assert(s::is_same_v<reverse::iterator_concept, s::random_access_iterator_tag>);
    static_assert(s::is_same_v<reverse::iterator_type, const short*>);
    static_assert(s::is_same_v<reverse::pointer, const short*>);
    static_assert(s::is_same_v<reverse::reference, const short&>);
    static_assert(s::is_same_v<reverse::value_type, short>);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_bounded_navigation(int (&sample)[3], int seed)
{
    namespace s = asc::std;
    int* step = sample;
    if (s::ranges::advance(step, 8, sample + 3) != 5 || step != sample + 3)
        return 5;
    s::ranges::iter_swap(sample, sample);
    s::ranges::iter_swap(sample, sample + 1);
    if (sample[0] != -seed || sample[1] != seed)
        return 6;
    if (s::ranges::next(sample + 0, 0) != sample || s::ranges::next(sample + 0, 8, sample + 3) != sample + 3)
        return 7;
    if (s::ranges::prev(sample + 3, 8, sample) != sample || s::ranges::prev(sample + 3, 0) != sample + 3)
        return 8;
    return 0;
}

template <class Iterator, class Boundary, class Counted>
asc_stl_lib_api bool at_end(const Iterator& it, const Boundary& boundary, const Counted& counted)
{
    return it == boundary && boundary == it && counted == asc::std::default_sentinel &&
        asc::std::default_sentinel == counted;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_iterator_sentinels(int (&sample)[3])
{
    namespace s = asc::std;
    using common = s::common_iterator<int*, const int*>;
    s::move_iterator<int*> first(sample), last(sample + 3);
    const s::move_sentinel<int*> boundary(sample + 3);
    s::counted_iterator<int*> c0(sample, 3), c3(sample + 3, 0);
    common a(sample), b(static_cast<const int*>(sample + 3));
    s::reverse_iterator<int*> r0(sample + 3), r1(sample + 2);
    if (!(first != boundary && boundary != first && c0 != c3 && c0 != s::default_sentinel && a != b && r0 != r1 &&
            s::unreachable_sentinel != sample + 3))
        return 2;
    if (last - first != 3 || first - boundary != -3 || boundary - last != 0 || c3 - c0 != 3 || c0 - c3 != -3 ||
        b - a != 3 || a - b != -3)
        return 3;
    if (!(at_end(last, boundary, c3) && r0 == r0 && a == a) || a == b)
        return 4;
    return 0;
}

asc_stl_lib_api int check(int seed)
{
    namespace s = asc::std;
    check_iterator_associated_types();
    using counted = s::counted_iterator<const short*>;
    using move_type = s::move_iterator<const short*>;
    using reverse = s::reverse_iterator<const short*>;
    check_iterator_traits();
    int sample[] = {seed, -seed, 0};
    if (const int failure = check_iterator_sentinels(sample))
        return failure;
    if (const int failure = check_bounded_navigation(sample, seed))
        return failure;
    const short values[] = {static_cast<short>(seed), -1};
    const counted empty(values, 0);
    return empty == s::default_sentinel && *move_type(values) == seed && *reverse(values + 2) == -1 ? 0 : 1;
}
}  // namespace asc_stl_test_iterator

#endif  // asc_stl_lib_guard_test_cases_asc_std_iterator_simd_checks_h
