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

#ifndef asc_stl_lib_guard_detail_memory_views_h
#define asc_stl_lib_guard_detail_memory_views_h

#include <asc/__detail/precondition.h>
#include <asc/std/limits>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__memory/arena.h>
#include <asc/__memory/compat_views.h>
#include <asc/__memory/storage_ref.h>

namespace asc {

template <class T>
struct memory_space_of;

template <class T>
inline constexpr memory_space memory_space_of_v = memory_space_of<T>::value;

template <class T>
struct memory_space_of<gm_span<T>> {
    static constexpr memory_space value = memory_space::global;
};

#if !CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
template <class T>
struct memory_space_of<ub_span<T>> {
    static constexpr memory_space value = memory_space::unified_buffer;
};
#endif

class pointer_attributes {
public:
    memory_space space{memory_space::local};
    bool host_accessible{false};
    bool device_accessible{false};
    __SIZE_TYPE__ allocation_bytes{0};
};

template <class Integer>
CANN_ASC_STL_API constexpr Integer aligned_size(Integer size, Integer alignment) noexcept
{
    if constexpr (::asc::std::numeric_limits<Integer>::is_signed) {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(size >= 0 && alignment >= 0, "negative size or alignment");
    }
    if (alignment == 0)
        return size;
    // Compute only the padding needed. An already aligned maximum needs no headroom.
    const Integer remainder = static_cast<Integer>(size % alignment);
    const Integer padding = remainder == 0 ? Integer(0) : static_cast<Integer>(alignment - remainder);
    CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(
        size <= ::asc::std::numeric_limits<Integer>::max() - padding, "aligned size is not representable");
    return static_cast<Integer>(size + padding);
}

template <class Integer>
CANN_ASC_STL_API constexpr bool is_aligned(Integer value, Integer alignment) noexcept
{
    // The minimum signed value divided by -1 has no representable quotient.
    if constexpr (::asc::std::numeric_limits<Integer>::is_signed) {
        if (alignment == -1)
            return true;
    }
    return alignment != 0 && value % alignment == 0;
}

template <class T>
CANN_ASC_STL_API constexpr bool is_aligned(T* pointer, __SIZE_TYPE__ alignment) noexcept
{
    return alignment != 0 && reinterpret_cast<__UINTPTR_TYPE__>(pointer) % alignment == 0;
}

}  // namespace asc

#endif  // asc_stl_lib_guard_detail_memory_views_h
