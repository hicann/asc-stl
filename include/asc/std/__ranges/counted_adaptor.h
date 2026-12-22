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

#ifndef asc_stl_lib_guard_std_detail_ranges_counted_adaptor_h
#define asc_stl_lib_guard_std_detail_ranges_counted_adaptor_h

#include <asc/__detail/assert.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__concepts/constructible.h>
#include <asc/std/__concepts/convertible_to.h>
#include <asc/std/__concepts/movable.h>
#include <asc/std/__functional/bind_back.h>
#include <asc/std/__ranges/all.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__ranges/range_adaptor.h>
#include <asc/std/__type_traits/decay.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/void_t.h>
#include <asc/std/__utility/cmp.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>

namespace asc::std::ranges::views {

template <class Function, class Range, class Difference, class = void>
struct __counted_adaptor_result {};
template <class Function, class Range, class Difference>
struct __counted_adaptor_result<Function, Range, Difference,
    void_t<all_t<Range>, enable_if_t<convertible_to<Difference, range_difference_t<all_t<Range>>>>>> {
    using type = decltype(Function{}(::asc::std::declval<Range>(), ::asc::std::declval<Difference>()));
};

// Clamp before narrowing. A size can exceed the signed difference type,
// or a narrow size type may not represent an otherwise valid count.
template <class Size, class Difference>
CANN_ASC_STL_API constexpr Difference __clamp_count(Size size, Difference count)
{
    if constexpr (is_integral_v<Size> && is_integral_v<Difference>) {
        return ::asc::std::cmp_less(+size, +count) ? static_cast<Difference>(size) : count;
    } else {
        const auto distance = static_cast<Difference>(size);
        return distance < count ? distance : count;
    }
}

// take and drop share count validation and binding while dispatching to their
// own algorithms. Bind the derived CPO so closures retain its original type.
template <class Derived, class Function>
struct __counted_adaptor {
    CANN_ASC_STL_DETAIL_TEMPLATE(class Range, class Difference, class View = all_t<Range>)
    CANN_ASC_STL_DETAIL_REQUIRES(view<View>&& convertible_to<Difference, range_difference_t<View>>)
    CANN_ASC_STL_API constexpr auto operator()(Range&& range, Difference&& count) const ->
        typename __counted_adaptor_result<Function, Range, Difference>::type
    {
        // Convert a user-defined count only once, before any fast path forms an iterator or unsigned size.
        range_difference_t<View> n = ::asc::std::forward<Difference>(count);
        CANN_ASC_STL_DETAIL_ASSERT(n >= 0, "views::take/drop: count must be nonnegative");
        return Function{}(::asc::std::forward<Range>(range), n);
    }

    CANN_ASC_STL_DETAIL_TEMPLATE(class Difference)
    CANN_ASC_STL_DETAIL_REQUIRES(
        constructible_from<decay_t<Difference>, Difference>&& move_constructible<decay_t<Difference>>)
    CANN_ASC_STL_API constexpr auto operator()(Difference&& count) const
    {
        return __pipeable(::asc::std::__bind_back(static_cast<const Derived&>(*this),
            ::asc::std::forward<Difference>(count)));  // NOLINT(build/include_what_you_use)
    }
};

}  // namespace asc::std::ranges::views

#endif  // asc_stl_lib_guard_std_detail_ranges_counted_adaptor_h
