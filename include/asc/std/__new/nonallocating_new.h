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

#ifndef asc_stl_lib_guard_std_detail_new_nonallocating_new_h
#define asc_stl_lib_guard_std_detail_new_nonallocating_new_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if !asc_stl_lib_detail_device_compilation()
#include <new>
#endif

#ifndef asc_stl_lib_detail_placement_new_declared
#define asc_stl_lib_detail_placement_new_declared
#if asc_stl_lib_detail_simd_compilation()
CANN_ASC_STL_DEVICE_API void* operator new(__SIZE_TYPE__, void* address) noexcept
{
    return address;
}
#elif asc_stl_lib_detail_device_compilation()
void* operator new(__SIZE_TYPE__, void* address) noexcept;
#endif
#endif

#if asc_stl_lib_detail_simd_compilation()
// The SIMT runtime wrapper already provides this placement overload.
CANN_ASC_STL_DEVICE_API void* operator new[](__SIZE_TYPE__, void* address) noexcept
{
    return address;
}
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

enum class align_val_t : __SIZE_TYPE__ {};
// The tag vocabulary is portable; compiler destroying-delete semantics remain
// a separate language capability and are not provided by declaring this type.
struct destroying_delete_t {
    explicit destroying_delete_t() = default;
};
inline constexpr destroying_delete_t destroying_delete{};
struct nothrow_t {
    explicit nothrow_t() = default;
};
inline constexpr nothrow_t nothrow{};

template <class T>
CANN_ASC_STL_API constexpr T* launder(T* pointer) noexcept
{
#if asc_stl_lib_detail_has_builtin(__builtin_launder) || defined(__GNUC__)
    return __builtin_launder(pointer);
#else
    return pointer;
#endif
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_new_nonallocating_new_h
