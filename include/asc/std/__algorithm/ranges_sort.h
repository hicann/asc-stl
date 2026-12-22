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

#ifndef asc_stl_lib_guard_std_detail_algorithm_ranges_sort_h
#define asc_stl_lib_guard_std_detail_algorithm_ranges_sort_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__algorithm/make_projected.h>
#include <asc/std/__algorithm/sort.h>
#include <asc/std/__functional/identity.h>
#include <asc/std/__functional/ranges_operations.h>
#include <asc/std/__iterator/concepts.h>
#include <asc/std/__iterator/next.h>
#include <asc/std/__iterator/sortable.h>
#include <asc/std/__ranges/access.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__ranges/dangling.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace ranges {
struct __sort_fn {
    CANN_ASC_STL_DETAIL_TEMPLATE(
        class Iterator, class Sentinel, class Compare = ranges::less, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(
        random_access_iterator<Iterator>&& sentinel_for<Sentinel, Iterator>&& sortable<Iterator, Compare, Projection>)
    CANN_ASC_STL_API constexpr Iterator operator()(
        Iterator first, Sentinel last, Compare compare = {}, Projection projection = {}) const
    {
        const auto end = ranges::__next_cpo{}(first, ::asc::std::move(last));
        ::asc::std::sort(
            first, end, ::asc::std::__make_projected(compare, projection));  // NOLINT(build/include_what_you_use)
        return end;
    }

    CANN_ASC_STL_DETAIL_TEMPLATE(class Range, class Compare = ranges::less, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(random_access_range<Range>&& sortable<iterator_t<Range>, Compare, Projection>)
    CANN_ASC_STL_API constexpr borrowed_iterator_t<Range> operator()(
        Range&& range, Compare compare = {}, Projection projection = {}) const
    {
        return (*this)(ranges::__begin_cpo{}(range), ranges::__end_cpo{}(range), ::asc::std::move(compare),
            ::asc::std::move(projection));  // NOLINT(build/include_what_you_use)
    }
};
inline constexpr __sort_fn sort{};
}  // namespace ranges

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_ranges_sort_h
