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

#ifndef asc_stl_lib_guard_std_detail_mdspan_default_accessor_h
#define asc_stl_lib_guard_std_detail_mdspan_default_accessor_h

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
#include <asc/std/__fwd/mdspan.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_abstract.h>
#include <asc/std/__type_traits/is_array.h>
#include <asc/std/__type_traits/is_convertible.h>
#include <asc/std/cstddef>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class Element>
struct default_accessor {
    static_assert(!is_array_v<Element>, "default_accessor: template argument may not be an array type");
    static_assert(!is_abstract_v<Element>, "default_accessor: template argument may not be an abstract class");

    using element_type = Element;
    using reference = Element&;
    using data_handle_type = Element*;
    using offset_policy = default_accessor;

    CANN_ASC_STL_API constexpr default_accessor() noexcept = default;

    template <class OtherElement,
        enable_if_t<is_convertible_v<OtherElement (*)[], element_type (*)[]>, int> = 0>  // NOLINT
    CANN_ASC_STL_API constexpr default_accessor(default_accessor<OtherElement>) noexcept
    {}

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
    CANN_ASC_STL_API static constexpr bool __detectably_invalid(data_handle_type pointer, size_t count) noexcept
    {
        return count != 0 && pointer == nullptr;
    }
#endif

    CANN_ASC_STL_API constexpr reference access(data_handle_type pointer, size_t index) const noexcept
    {
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
        CANN_ASC_STL_DETAIL_ASSERT(pointer != nullptr, "default_accessor::access: invalid data handle");
#endif
        return pointer[index];
    }
    CANN_ASC_STL_API constexpr data_handle_type offset(data_handle_type pointer, size_t index) const noexcept
    {
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
        CANN_ASC_STL_DETAIL_ASSERT(index == 0 || pointer != nullptr, "default_accessor::offset: invalid data handle");
#endif
        return pointer + index;
    }
};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_mdspan_default_accessor_h
