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

#ifndef asc_stl_lib_guard_std_detail_algorithm_ranges_find_if_not_h
#define asc_stl_lib_guard_std_detail_algorithm_ranges_find_if_not_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/__detail/execution_space.h>
#include <asc/std/__algorithm/ranges_find_if.h>
#include <asc/std/__functional/identity.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__functional/ranges_operations.h>
#include <asc/std/__iterator/concepts.h>
#include <asc/std/__iterator/projected.h>
#include <asc/std/__ranges/access.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__ranges/dangling.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

#if !defined(CANN_ASC_STL_DETAIL_FIND_IF_NOT_DEFINED)
#define CANN_ASC_STL_DETAIL_FIND_IF_NOT_DEFINED
template <class InputIterator, class Predicate>
CANN_ASC_STL_API constexpr InputIterator find_if_not(InputIterator first, InputIterator last, Predicate predicate)
{
    for (; first != last; ++first) {
        if (!predicate(*first)) {
            break;
        }
    }
    return first;
}
#endif

namespace ranges {
template <class Predicate>
struct __not_pred {
    CANN_ASC_STL_API constexpr __not_pred(Predicate& predicate) noexcept : __pred_(predicate)
    {}

    Predicate& __pred_;

    template <class T>
    CANN_ASC_STL_API constexpr auto operator()(T&& value) const
    {
        return !::asc::std::invoke(__pred_, ::asc::std::forward<T>(value));
    }
};

struct __find_if_not_fn {
    CANN_ASC_STL_DETAIL_TEMPLATE(class Iterator, class Sentinel, class Predicate, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(input_iterator<Iterator>&& sentinel_for<Sentinel, Iterator>&&
            indirect_unary_predicate<Predicate, projected<Iterator, Projection>>)
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr Iterator operator()(
        Iterator first, Sentinel last, Predicate predicate, Projection projection = {}) const
    {
        return ranges::__find_if_fn{}(::asc::std::move(first), ::asc::std::move(last), __not_pred{predicate},
            ::asc::std::move(projection));  // NOLINT(build/include_what_you_use)
    }

    CANN_ASC_STL_DETAIL_TEMPLATE(class Range, class Predicate, class Projection = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(
        input_range<Range>&& indirect_unary_predicate<Predicate, projected<iterator_t<Range>, Projection>>)
    CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr borrowed_iterator_t<Range> operator()(
        Range&& range, Predicate predicate, Projection projection = {}) const
    {
        return ranges::__find_if_fn{}(::asc::std::forward<Range>(range), __not_pred{predicate},
            ::asc::std::move(projection));  // NOLINT(build/include_what_you_use)
    }
};
inline constexpr __find_if_not_fn find_if_not{};
}  // namespace ranges

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_ranges_find_if_not_h
