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

#ifndef asc_stl_lib_guard_std_detail_iterator_insert_iterator_h
#define asc_stl_lib_guard_std_detail_iterator_insert_iterator_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__iterator/iterator.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__memory/addressof.h>
#include <asc/std/__utility/ctad_support.h>
#include <asc/std/__utility/move.h>
#include <asc/std/cstddef>

// Base asc/__config has no standard-version number macro, so key the local
// STD_VER ladder on CANN_ASC_STL_DETAIL_CPLUSPLUS instead.
#ifndef CANN_ASC_STL_DETAIL_STD_VER
#if CANN_ASC_STL_DETAIL_CPLUSPLUS <= 199711L
#define CANN_ASC_STL_DETAIL_STD_VER 2003
#elif CANN_ASC_STL_DETAIL_CPLUSPLUS <= 201103L
#define CANN_ASC_STL_DETAIL_STD_VER 2011
#elif CANN_ASC_STL_DETAIL_CPLUSPLUS <= 201402L
#define CANN_ASC_STL_DETAIL_STD_VER 2014
#elif CANN_ASC_STL_DETAIL_CPLUSPLUS <= 201703L
#define CANN_ASC_STL_DETAIL_STD_VER 2017
#elif CANN_ASC_STL_DETAIL_CPLUSPLUS <= 202002L
#define CANN_ASC_STL_DETAIL_STD_VER 2020
#elif CANN_ASC_STL_DETAIL_CPLUSPLUS <= 202302L
#define CANN_ASC_STL_DETAIL_STD_VER 2023
#else
#define CANN_ASC_STL_DETAIL_STD_VER 2024
#endif
#endif  // CANN_ASC_STL_DETAIL_STD_VER

CANN_ASC_STL_BEGIN_NAMESPACE

template <class _Container>
using __insert_iterator_iter_t = typename _Container::iterator;

template <class _Container>
class insert_iterator {
protected:
    _Container* container;
    __insert_iterator_iter_t<_Container> iter;

public:
    using iterator_category = output_iterator_tag;
    using value_type = void;
#if CANN_ASC_STL_DETAIL_STD_VER > 2017
    using difference_type = ptrdiff_t;
#else
    using difference_type = void;
#endif
    using pointer = void;
    using reference = void;
    using container_type = _Container;

    CANN_ASC_STL_API constexpr insert_iterator(_Container& __x, __insert_iterator_iter_t<_Container> __i)
        : container(::asc::std::addressof(__x)), iter(__i)
    {}

    CANN_ASC_STL_API constexpr insert_iterator& operator=(const typename _Container::value_type& __value)
    {
        iter = container->insert(iter, __value);
        ++iter;
        return *this;
    }

    CANN_ASC_STL_API constexpr insert_iterator& operator=(typename _Container::value_type&& __value)
    {
        iter = container->insert(iter, ::asc::std::move(__value));  // NOLINT(build/include_what_you_use)
        ++iter;
        return *this;
    }

    CANN_ASC_STL_API constexpr insert_iterator& operator*() noexcept
    {
        return *this;
    }

    CANN_ASC_STL_API constexpr insert_iterator& operator++() noexcept
    {
        return *this;
    }

    CANN_ASC_STL_API constexpr insert_iterator& operator++(int) noexcept
    {
        return *this;
    }
};
CANN_ASC_STL_DETAIL_CTAD_SUPPORTED_FOR_TYPE(insert_iterator);

template <class _Container>
CANN_ASC_STL_API constexpr insert_iterator<_Container> inserter(
    _Container& __x, __insert_iterator_iter_t<_Container> __i)
{
    return insert_iterator<_Container>(__x, __i);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_iterator_insert_iterator_h
