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

#ifndef asc_stl_lib_guard_std_detail_algorithm_ranges_for_each_n_h
#define asc_stl_lib_guard_std_detail_algorithm_ranges_for_each_n_h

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
#include <asc/std/__algorithm/in_fun_result.h>
#include <asc/std/__functional/identity.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__iterator/concepts.h>
#include <asc/std/__iterator/incrementable_traits.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__iterator/projected.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__type_traits/void_t.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace ranges {

template <class _Iter, class _Func>
using for_each_n_result = in_fun_result<_Iter, _Func>;

namespace __for_each_n {

template <class Iter, class Function, class Projection, class = void>
inline constexpr bool __can_for_each_n = false;
template <class Iter, class Function, class Projection>
inline constexpr bool __can_for_each_n<Iter, Function, Projection,
    void_t<decltype(*::asc::std::declval<Iter&>()), decltype(++::asc::std::declval<Iter&>()),
        decltype(::asc::std::invoke(::asc::std::declval<Function&>(),
            ::asc::std::invoke(::asc::std::declval<Projection&>(), *::asc::std::declval<Iter&>())))>> = true;

struct __fn {
    // Constraints stay expression-level (dereferenceable, incrementable,
    // predicate invocable through the projection): existing callers invoke this
    // customization point with classic bare iterators exposing only
    // operator*/operator++, which standard input_iterator-level validation
    // would reject.
    CANN_ASC_STL_DETAIL_TEMPLATE(class _Iter, class _Func, class _Proj = identity)
    CANN_ASC_STL_DETAIL_REQUIRES(__can_for_each_n<_Iter, _Func, _Proj>)
    CANN_ASC_STL_API constexpr for_each_n_result<_Iter, _Func> operator()(
        _Iter __first, iter_difference_t<_Iter> __count, _Func __func, _Proj __proj = {}) const
    {
        CANN_ASC_STL_DETAIL_ASSERT(__count >= 0, "ranges::for_each_n: count must be nonnegative");
        while (__count > 0) {
            ::asc::std::invoke(__func, ::asc::std::invoke(__proj, *__first));
            ++__first;
            --__count;
        }
        return {::asc::std::move(__first), ::asc::std::move(__func)};  // NOLINT(build/include_what_you_use)
    }
};
}  // namespace __for_each_n

inline namespace __cpo {
inline constexpr auto for_each_n = __for_each_n::__fn{};
}  // namespace __cpo

}  // namespace ranges

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_ranges_for_each_n_h
