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

#ifndef ASC_STL_TEST_ITERATOR_SIMD_CHECKS_H
#define ASC_STL_TEST_ITERATOR_SIMD_CHECKS_H

#include <asc/std/iterator>
#include <asc/std/type_traits>

namespace asc_stl_test_iterator {
struct destination {
    using value_type = short;
    using iterator = short*;
};
struct choose_reference {
    CANN_ASC_STL_API const short& operator()(const short& value) const
    {
        return value;
    }
};
struct unsized_end {
    const short* end;
    friend CANN_ASC_STL_API bool operator==(unsized_end s, const short* p)
    {
        return s.end == p;
    }
    friend CANN_ASC_STL_API bool operator==(const short* p, unsized_end s)
    {
        return s == p;
    }
    friend CANN_ASC_STL_API bool operator!=(unsized_end s, const short* p)
    {
        return !(s == p);
    }
    friend CANN_ASC_STL_API bool operator!=(const short* p, unsized_end s)
    {
        return !(s == p);
    }
    friend CANN_ASC_STL_API asc::std::ptrdiff_t operator-(unsized_end s, const short* p)
    {
        return s.end - p;
    }
    friend CANN_ASC_STL_API asc::std::ptrdiff_t operator-(const short* p, unsized_end s)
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
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
#if CANN_ASC_STL_DETAIL_HAS_CXX20()
    using output_difference = s::ptrdiff_t;
#else
    using output_difference = void;
#endif
    using back = s::back_insert_iterator<destination>;
    using front = s::front_insert_iterator<destination>;
    using insert = s::insert_iterator<destination>;
    using counted = s::counted_iterator<const short*>;
    using legacy = s::iterator<s::forward_iterator_tag, short, long, const short*, const short&>;
    using move_type = s::move_iterator<const short*>;
    using reverse = s::reverse_iterator<const short*>;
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
    const short values[] = {static_cast<short>(seed), -1};
    const counted empty(values, 0);
    return empty == s::default_sentinel && *move_type(values) == seed && *reverse(values + 2) == -1 ? 0 : 1;
}
}  // namespace asc_stl_test_iterator

#endif  // ASC_STL_TEST_ITERATOR_SIMD_CHECKS_H
