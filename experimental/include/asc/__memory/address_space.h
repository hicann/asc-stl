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

#ifndef asc_stl_lib_experimental_memory_address_space_h
#define asc_stl_lib_experimental_memory_address_space_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/__memory/storage_ref.h>
#include <asc/std/span>
#include <asc/std/type_traits>
#include <asc/std/cstdint>

namespace asc {

namespace detail {

enum class memory_address_kind { unqualified, global, unified_buffer };

template <class T>
inline constexpr memory_address_kind memory_pointer_kind = memory_address_kind::unqualified;

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION() && defined(__NPU_ARCH__)
template <class T>
inline constexpr memory_address_kind memory_pointer_kind<__gm__ T*> = memory_address_kind::global;
template <class T>
inline constexpr memory_address_kind memory_pointer_kind<__ubuf__ T*> = memory_address_kind::unified_buffer;
#endif

template <class T, memory_address_kind = memory_pointer_kind<T>>
struct space_identity {};
template <class T>
struct space_identity<T, memory_address_kind::global>
    : asc::std::integral_constant<memory_space, memory_space::global> {};
template <class T>
struct space_identity<T, memory_address_kind::unified_buffer>
    : asc::std::integral_constant<memory_space, memory_space::unified_buffer> {};

}  // namespace detail

template <class T>
struct memory_space_of : detail::space_identity<T> {};
template <class T>
struct memory_space_of<const T> : memory_space_of<T> {};
template <class T>
struct memory_space_of<volatile T> : memory_space_of<T> {};
template <class T>
struct memory_space_of<const volatile T> : memory_space_of<T> {};
template <class T>
struct memory_space_of<T&> : memory_space_of<T> {};
template <class T>
struct memory_space_of<T&&> : memory_space_of<T> {};
template <class T, asc::std::size_t Extent>
struct memory_space_of<asc::std::span<T, Extent>> : memory_space_of<T*> {};
template <class T>
inline constexpr memory_space memory_space_of_v = memory_space_of<T>::value;

template <class Integer,
    asc::std::enable_if_t<
        asc::std::is_integral_v<Integer> && !asc::std::is_same_v<Integer, bool> && sizeof(Integer) <= 8, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr bool is_aligned(Integer value, Integer alignment) noexcept
{
    return value >= 0 && alignment > 0 && value % alignment == 0;
}

template <class T, asc::std::enable_if_t<!asc::std::is_function_v<T>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr bool is_aligned(T* pointer, asc::std::size_t alignment) noexcept
{
    return alignment != 0 &&
        (pointer != nullptr || detail::memory_pointer_kind<T*> == detail::memory_address_kind::unified_buffer) &&
        reinterpret_cast<asc::std::uintptr_t>(pointer) % alignment == 0;
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_memory_address_space_h
