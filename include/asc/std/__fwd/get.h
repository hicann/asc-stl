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

#ifndef asc_stl_lib_guard_std_detail_fwd_get_h
#define asc_stl_lib_guard_std_detail_fwd_get_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/copyable.h>
#include <asc/std/__fwd/array.h>
#include <asc/std/__fwd/complex.h>
#include <asc/std/__fwd/pair.h>
#include <asc/std/__fwd/subrange.h>
#include <asc/std/__fwd/tuple.h>
#include <asc/std/__tuple/tuple_element.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/cstddef>

CANN_ASC_STL_BEGIN_NAMESPACE

template <size_t Index, class... Types>
CANN_ASC_STL_API constexpr tuple_element_t<Index, tuple<Types...>>& get(tuple<Types...>&) noexcept;
template <size_t Index, class... Types>
CANN_ASC_STL_API constexpr const tuple_element_t<Index, tuple<Types...>>& get(const tuple<Types...>&) noexcept;
template <size_t Index, class... Types>
CANN_ASC_STL_API constexpr tuple_element_t<Index, tuple<Types...>>&& get(tuple<Types...>&&) noexcept;
template <size_t Index, class... Types>
CANN_ASC_STL_API constexpr const tuple_element_t<Index, tuple<Types...>>&&  // NOLINT(build/include_what_you_use)
get(const tuple<Types...>&&) noexcept;                                      // NOLINT(build/include_what_you_use)

template <size_t Index, class T1, class T2>
CANN_ASC_STL_API constexpr tuple_element_t<Index, pair<T1, T2>>& get(pair<T1, T2>&) noexcept;
template <size_t Index, class T1, class T2>
CANN_ASC_STL_API constexpr const tuple_element_t<Index, pair<T1, T2>>& get(const pair<T1, T2>&) noexcept;
template <size_t Index, class T1, class T2>
CANN_ASC_STL_API constexpr tuple_element_t<Index, pair<T1, T2>>&& get(pair<T1, T2>&&) noexcept;
template <size_t Index, class T1, class T2>
CANN_ASC_STL_API constexpr const tuple_element_t<Index, pair<T1, T2>>&& get(const pair<T1, T2>&&) noexcept;

template <size_t Index, class T, size_t Size>
CANN_ASC_STL_API constexpr T& get(array<T, Size>&) noexcept;
template <size_t Index, class T, size_t Size>
CANN_ASC_STL_API constexpr const T& get(const array<T, Size>&) noexcept;
template <size_t Index, class T, size_t Size>
CANN_ASC_STL_API constexpr T&& get(array<T, Size>&&) noexcept;
template <size_t Index, class T, size_t Size>
CANN_ASC_STL_API constexpr const T&& get(const array<T, Size>&&) noexcept;

template <size_t Index, class T>
CANN_ASC_STL_API constexpr T& get(complex<T>&) noexcept;
template <size_t Index, class T>
CANN_ASC_STL_API constexpr const T& get(const complex<T>&) noexcept;
template <size_t Index, class T>
CANN_ASC_STL_API constexpr T&& get(complex<T>&&) noexcept;
template <size_t Index, class T>
CANN_ASC_STL_API constexpr const T&& get(const complex<T>&&) noexcept;

template <size_t Index, class TupleLike>
CANN_ASC_STL_API constexpr decltype(auto) __adl_get(TupleLike&& value) noexcept(
    noexcept(get<Index>(::asc::std::forward<TupleLike>(value))))
{
    // The using declaration inside the function body makes asc::std::get
    // visible through ordinary lookup while preserving the ADL path for host
    // STL types (where a using declaration cannot be expanded outside the
    // class).
    using ::asc::std::get;
    return get<Index>(::asc::std::forward<TupleLike>(value));  // NOLINT(build/include_what_you_use)
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_fwd_get_h
