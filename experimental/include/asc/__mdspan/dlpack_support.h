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

#ifndef asc_stl_lib_experimental_mdspan_dlpack_support_h
#define asc_stl_lib_experimental_mdspan_dlpack_support_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "dlpack_abi.h"

#if asc_stl_lib_experimental_mdspan_dlpack
#include "layout_stride_relaxed.h"
#include "views.h"
#include <asc/__numeric_types/storage.h>
#include <stdexcept>

#if asc_stl_lib_experimental_acl
#include <acl/acl.h>
#endif

namespace asc::detail {

template <class T>
inline constexpr bool dl_scalar = !asc::std::is_volatile_v<T> &&
    (standard_integer<asc::std::remove_const_t<T>> || asc::std::is_same_v<asc::std::remove_const_t<T>, float> ||
        asc::std::is_same_v<asc::std::remove_const_t<T>, double> ||
        asc::std::is_same_v<asc::std::remove_const_t<T>, asc::float16> ||
        asc::std::is_same_v<asc::std::remove_const_t<T>, asc::bfloat16>);

template <class T>
constexpr DLDataType dl_dtype() noexcept
{
    using Element = asc::std::remove_const_t<T>;
    if constexpr (asc::std::is_same_v<Element, asc::bfloat16>) {
        return {kDLBfloat, 16, 1};
    } else if constexpr (asc::std::is_same_v<Element, asc::float16>) {
        return {kDLFloat, 16, 1};
    } else {
        constexpr auto code =
            asc::std::is_floating_point_v<T> ? kDLFloat : (asc::std::is_signed_v<T> ? kDLInt : kDLUInt);
        return {static_cast<asc::std::uint8_t>(code), static_cast<asc::std::uint8_t>(8 * sizeof(T)), 1};
    }
}

template <class L>
inline constexpr bool dl_layout = standard_mdspan_layout_v<L> || asc::std::is_same_v<L, layout_stride_relaxed>;

template <class Mapping, asc::std::size_t... Axis>
constexpr auto zero_offset(const Mapping& map, asc::std::index_sequence<Axis...>) noexcept
{
    return map((static_cast<void>(Axis), 0)...);
}

#if asc_stl_lib_experimental_acl
inline asc::std::int32_t dl_current_device()
{
    int device = -1;
    if (aclrtGetDevice(&device) != ACL_SUCCESS || device < 0) {
        throw ::std::runtime_error("cannot obtain the current ACL device for the DLPack view");
    }
    return device;
}

inline asc::std::int32_t dl_pointer_device(const void* pointer)
{
    aclrtPtrAttributes attributes{};
    if (aclrtPointerGetAttributes(pointer, &attributes) != ACL_SUCCESS) {
        throw ::std::runtime_error("cannot query the GM address for the DLPack view");
    }
    if (attributes.location.type != ACL_MEM_LOCATION_TYPE_DEVICE ||
        !representable<asc::std::int32_t>(attributes.location.id)) {
        throw ::std::invalid_argument("DLPack address does not identify a registered GM allocation");
    }
    return static_cast<asc::std::int32_t>(attributes.location.id);
}
#endif

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_mdspan_dlpack

#endif  // asc_stl_lib_experimental_mdspan_dlpack_support_h
