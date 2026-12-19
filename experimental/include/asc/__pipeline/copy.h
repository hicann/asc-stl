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

#ifndef asc_stl_lib_experimental_pipeline_copy_h
#define asc_stl_lib_experimental_pipeline_copy_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__type_traits/is_trivially_copyable.h>
#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include <asc/__detail/precondition.h>
#include "stages.h"

namespace asc {

enum async_contract_fulfillment { none = 0, async = 1 };

template <asc::std::size_t A>
struct aligned_size_t {
    static_assert(A != 0 && (A & (A - 1)) == 0, "copy alignment must be a power of two");
    static constexpr asc::std::size_t align = A;
    asc::std::size_t value;

    asc_stl_lib_experimental_host_device explicit constexpr aligned_size_t(asc::std::size_t bytes) : value(bytes)
    {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(bytes % A == 0, "copy size must be a multiple of its alignment");
    }
    asc_stl_lib_experimental_host_device constexpr operator asc::std::size_t() const noexcept
    {
        return value;
    }
};

#if asc_stl_lib_experimental_pure_simt

namespace detail {

template <class Size>
inline constexpr asc::std::size_t pipeline_alignment = 0;
template <>
inline constexpr asc::std::size_t pipeline_alignment<asc::std::size_t> = 1;
template <asc::std::size_t A>
inline constexpr asc::std::size_t pipeline_alignment<aligned_size_t<A>> = A;

template <class Size>
__aicore__ inline void pipeline_copy_bytes(
    void* dst, const void* src, Size size, asc::std::size_t first, asc::std::size_t stride)
{
    const asc::std::size_t bytes = size;
    constexpr auto alignment = pipeline_alignment<Size>;
    if constexpr (alignment > 1) {
        // The public value can change after construction. A UB address of zero is aligned.
        CANN_ASC_STL_DETAIL_PRECONDITION(bytes == 0 ||
            (bytes % alignment == 0 && reinterpret_cast<asc::std::uintptr_t>(dst) % alignment == 0 &&
                reinterpret_cast<asc::std::uintptr_t>(src) % alignment == 0),
            "copy requires aligned addresses and byte count");
    }
    auto* output = static_cast<unsigned char*>(dst);
    const auto* input = static_cast<const unsigned char*>(src);
    for (auto offset = first; offset < bytes; offset += stride) {
        output[offset] = input[offset];
    }
}

template <class Group, class Size>
__aicore__ async_contract_fulfillment pipeline_copy_block(
    const Group& group, void* dst, const void* src, Size bytes)
{
    static_assert(asc::std::is_same_v<Group, cooperative_groups::thread_block>, "copy requires a complete block");
    pipeline_copy_bytes(dst, src, bytes, group.thread_rank(), group.size());
    // A zero-byte copy still participates in the collective.
    group.sync();
    return none;
}

}  // namespace detail

template <class Group, class T, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(
    const Group& group, T* dst, const T* src, asc::std::size_t bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    static_assert(asc::std::is_trivially_copyable_v<T>, "copy requires a trivially copyable element");
    return detail::pipeline_copy_block(group, dst, src, bytes);
}

template <class Group, class T, asc::std::size_t A, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(
    const Group& group, T* dst, const T* src, aligned_size_t<A> bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    static_assert(asc::std::is_trivially_copyable_v<T>, "copy requires a trivially copyable element");
    static_assert(A >= alignof(T), "copy alignment is less than the element alignment");
    return detail::pipeline_copy_block(group, dst, src, bytes);
}

template <class Group, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(
    const Group& group, void* dst, const void* src, asc::std::size_t bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    return detail::pipeline_copy_block(group, dst, src, bytes);
}

template <class Group, asc::std::size_t A, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(
    const Group& group, void* dst, const void* src, aligned_size_t<A> bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    return detail::pipeline_copy_block(group, dst, src, bytes);
}

template <class T, class Size, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(T* dst, const T* src, Size bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    static_assert(asc::std::is_trivially_copyable_v<T>, "copy requires a trivially copyable element");
    static_assert(asc::std::is_same_v<Size, asc::std::size_t> || detail::pipeline_alignment<Size> >= alignof(T),
        "copy requires a byte count or a compatible alignment");
    detail::pipeline_copy_bytes(dst, src, bytes, 0, 1);
    return none;
}

template <class Size, thread_scope Scope>
__aicore__ async_contract_fulfillment memcpy_async(void* dst, const void* src, Size bytes, pipeline<Scope>& pipe)
{
    CANN_ASC_STL_DETAIL_PRECONDITION(detail::pipeline_active(pipe), "pipeline handle is no longer active");
    static_assert(detail::pipeline_alignment<Size> != 0, "copy requires a byte count or an aligned size");
    detail::pipeline_copy_bytes(dst, src, bytes, 0, 1);
    return none;
}

#endif  // asc_stl_lib_experimental_pure_simt

}  // namespace asc

#endif  // asc_stl_lib_experimental_pipeline_copy_h
