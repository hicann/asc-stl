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

#ifndef asc_stl_lib_experimental_iterator_zip_transform_h
#define asc_stl_lib_experimental_iterator_zip_transform_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "../__functional/zip_function.h"
#include "zip_iterator.h"

namespace asc {

template <class Function, class... Iterators>
using zip_transform_iterator = transform_iterator<zip_function<Function>, zip_iterator<Iterators...>>;

template <class F, class... I,
    ::asc::std::enable_if_t<(detail::iterator_detail::readable<I>::value && ...) &&
            detail::iterator_detail::valid_read<zip_function<::asc::std::decay_t<F>>, zip_iterator<I...>>::value,
        int> = 0>
CANN_ASC_STL_API constexpr zip_transform_iterator<::asc::std::decay_t<F>, I...> make_zip_transform_iterator(
    F&& function,
    I... current) noexcept(noexcept(make_transform_iterator(make_zip_iterator(::asc::std::move(current)...),
    make_zip_function(::asc::std::forward<F>(function)))))
{
    return make_transform_iterator(
        // NOLINTNEXTLINE(build/include_what_you_use)
        make_zip_iterator(::asc::std::move(current)...), make_zip_function(::asc::std::forward<F>(function)));
}
}  // namespace asc

#endif  // asc_stl_lib_experimental_iterator_zip_transform_h
