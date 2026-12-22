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

#ifndef asc_stl_lib_guard_std_detail_memory_runtime_assume_aligned_h
#define asc_stl_lib_guard_std_detail_memory_runtime_assume_aligned_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__cstddef/types.h>
#include <asc/std/__type_traits/remove_volatile.h>
#include <asc/std/cstdint>

// Base asc/__config provides no CANN_ASC_STL_DETAIL_ASSUME macro, so inline
// its minimal semantic equivalent here, #ifndef-guarded against redefinition.
#ifndef CANN_ASC_STL_DETAIL_ASSUME
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_assume)
#define CANN_ASC_STL_DETAIL_ASSUME(...) __builtin_assume(__VA_ARGS__)
#else
#define CANN_ASC_STL_DETAIL_ASSUME(...) ((void)sizeof(!(__VA_ARGS__)))
#endif
#endif  // CANN_ASC_STL_DETAIL_ASSUME

CANN_ASC_STL_BEGIN_NAMESPACE

template <typename _Tp>
[[nodiscard]] CANN_ASC_STL_API _Tp* __runtime_assume_aligned(_Tp* __ptr, ::asc::std::size_t __alignment) noexcept
{
#if CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_assume_aligned) || CANN_ASC_STL_DETAIL_COMPILER_GCC
    using _Up = remove_volatile_t<_Tp>;
    if (__alignment == 1) {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 1));
    } else if (__alignment == 2) {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 2));
    } else if (__alignment == 4) {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 4));
    } else if (__alignment == 8) {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 8));
    } else if (__alignment == 16) {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 16));
    } else {
        return static_cast<_Tp*>(__builtin_assume_aligned(const_cast<_Up*>(__ptr), 32));
    }
#else
    // Without the builtin, still keep the alignment assumption (the
    // optimization hint is not lost) instead of dropping it by passing the
    // pointer through unchanged.
    CANN_ASC_STL_DETAIL_ASSUME(reinterpret_cast< ::asc::std::uintptr_t>(__ptr) % __alignment == 0);
    return __ptr;
#endif  // CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_assume_aligned) || CANN_ASC_STL_DETAIL_COMPILER_GCC
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_memory_runtime_assume_aligned_h
