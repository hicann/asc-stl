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

#ifndef asc_stl_lib_guard_std_detail_tuple_tie_h
#define asc_stl_lib_guard_std_detail_tuple_tie_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__functional/unwrap_ref.h>
#include <asc/std/__tuple/tuple.h>
#include <asc/std/__type_traits/is_nothrow_constructible.h>
#include <asc/std/__utility/forward.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class... Types>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr tuple<Types&...> tie(Types&... values) noexcept
{
    return tuple<Types&...>(values...);
}
template <class... Types>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr tuple<Types&&...> forward_as_tuple(Types&&... values) noexcept
{
    return tuple<Types&&...>(::asc::std::forward<Types>(values)...);
}
template <class... Types>
CANN_ASC_STL_NODISCARD CANN_ASC_STL_API constexpr tuple<unwrap_ref_decay_t<Types>...> make_tuple(
    Types&&... values) noexcept(is_nothrow_constructible_v<tuple<unwrap_ref_decay_t<Types>...>, Types...>)
{
    return tuple<unwrap_ref_decay_t<Types>...>(  // NOLINT(build/include_what_you_use)
        ::asc::std::forward<Types>(values)...);  // NOLINT(build/include_what_you_use)
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_tuple_tie_h
