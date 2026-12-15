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

#ifndef asc_stl_lib_experimental_mdspan_view_access_h
#define asc_stl_lib_experimental_mdspan_view_access_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/span>
#include "../__detail/config.h"
#include <asc/std/type_traits>

#if asc_stl_lib_experimental_registers
namespace asc {
namespace detail {

// A UB span carries the address space on its element type. Local accumulators do not.
template <class T>
struct local_element {
    using type = T;
};

template <class T>
struct local_element<__ubuf__ T> {
    using type = T;
};

template <class View>
using local_element_t = typename local_element<typename View::element_type>::type;

template <class View, class = void>
inline constexpr unsigned view_rank = 1;
template <class View>
inline constexpr unsigned view_rank<View, asc::std::void_t<decltype(View::rank())>> = View::rank();

template <class T, asc::std::size_t Extent>
__aicore__ decltype(auto) rank_one_element(asc::std::span<T, Extent>& view, asc::std::size_t i) noexcept
{
    return view[i];
}

template <class View>
__aicore__ decltype(auto) rank_one_element(View& view, asc::std::size_t i) noexcept
{
    return view(i);
}

}  // namespace detail
}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_mdspan_view_access_h
