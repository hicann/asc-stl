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

#ifndef asc_stl_lib_experimental_memory_simt_address_space_h
#define asc_stl_lib_experimental_memory_simt_address_space_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/__memory/storage_ref.h>
#include <asc/std/type_traits>
#include <asc/std/cstdint>
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
#include <simt_api/device_functions.h>
#endif

namespace asc {

#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
template <class T>
__aicore__ inline bool is_gm_address(T* pointer) noexcept
{
    return pointer != nullptr && __isGlobal(pointer) != 0;
}

__aicore__ inline bool is_ub_address(const void* pointer) noexcept
{
    return pointer != nullptr && __isUbuf(pointer) != 0;
}

template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ inline T* pointer_from_address(asc::std::uintptr_t address) noexcept
{
    if constexpr (Space == memory_space::global) {
        return static_cast<T*>(__cvta_global_to_generic(address));
    } else {
        return static_cast<T*>(__cvta_ubuf_to_generic(address));
    }
}

template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ inline asc::std::uintptr_t space_address(T* pointer) noexcept
{
    if constexpr (Space == memory_space::global) {
        return __cvta_generic_to_global(pointer);
    } else {
        return __cvta_generic_to_ubuf(pointer);
    }
}
#else
bool is_ub_address(const void*) noexcept = delete;
#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_memory_simt_address_space_h
