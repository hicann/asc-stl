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

#ifndef asc_stl_lib_guard_std_detail_algorithm_ranges_find_h
#define asc_stl_lib_guard_std_detail_algorithm_ranges_find_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__functional/identity.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__functional/ranges_operations.h>
#include <asc/std/__iterator/concepts.h>
#include <asc/std/__iterator/projected.h>
#include <asc/std/__ranges/access.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__ranges/dangling.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace ranges {
struct __find_fn {
    CANN_ASC_STL_DETAIL_TEMPLATE(class Iterator, class Sentinel, class T, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(input_iterator<Iterator>&& sentinel_for<Sentinel, Iterator>&&
            indirect_binary_predicate<ranges::equal_to, projected<Iterator, Projection>, const T*>)
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr Iterator operator()(
        Iterator first, Sentinel last, const T& value, Projection projection = {}) const
    {
        for (; first != last; ++first) {
            if (ranges::equal_to{}(::asc::std::invoke(projection, *first), value)) {
                break;
            }
        }
        return first;
    }

    CANN_ASC_STL_DETAIL_TEMPLATE(class Range, class T, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(input_range<Range>&&
            indirect_binary_predicate<ranges::equal_to, projected<iterator_t<Range>, Projection>, const T*>)
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr borrowed_iterator_t<Range> operator()(
        Range&& range, const T& value, Projection projection = {}) const
    {
        return (*this)(ranges::__begin_cpo{}(range), ranges::__end_cpo{}(range), value,
            ::asc::std::move(projection));  // NOLINT(build/include_what_you_use)
    }
};
inline constexpr __find_fn find{};
}  // namespace ranges

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_ranges_find_h
