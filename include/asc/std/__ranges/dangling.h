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

#ifndef asc_stl_lib_guard_std_detail_ranges_dangling_h
#define asc_stl_lib_guard_std_detail_ranges_dangling_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__ranges/access.h>
#include <asc/std/__ranges/concepts.h>
#include <asc/std/__type_traits/enable_if.h>

asc_stl_lib_begin_namespace

namespace ranges {
struct dangling {
    asc_stl_lib_api constexpr dangling() noexcept = default;
    template <class... Args>
    asc_stl_lib_api constexpr dangling(Args&&...) noexcept
    {}
};
template <class R, class = void>
struct __borrowed_iterator {
    using type = dangling;
};
template <class R>
struct __borrowed_iterator<R, enable_if_t<is_lvalue_reference_v<R> || enable_borrowed_range<remove_cvref_t<R>>>> {
    using type = iterator_t<R>;
};
template <class R>
using borrowed_iterator_t = typename __borrowed_iterator<R>::type;
}  // namespace ranges

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_ranges_dangling_h
