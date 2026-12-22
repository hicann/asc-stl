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

#ifndef asc_stl_lib_guard_detail_memory_compat_views_h
#define asc_stl_lib_guard_detail_memory_compat_views_h

#include <asc/__detail/precondition.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
#define CANN_ASC_STL_DETAIL_MEMORY_GM __gm__
#define CANN_ASC_STL_DETAIL_MEMORY_UB __ubuf__
#else
#define CANN_ASC_STL_DETAIL_MEMORY_GM
#define CANN_ASC_STL_DETAIL_MEMORY_UB
#endif

namespace asc {

template <class T>
class gm_span {
public:
    using element_type = T;
    using pointer = CANN_ASC_STL_DETAIL_MEMORY_GM T*;
    using size_type = __SIZE_TYPE__;

    CANN_ASC_STL_API constexpr gm_span() noexcept = default;
    CANN_ASC_STL_API constexpr gm_span(pointer data, size_type size) noexcept : data_(data), size_(size)
    {}

    CANN_ASC_STL_API constexpr pointer data() const noexcept
    {
        return data_;
    }
    CANN_ASC_STL_API constexpr size_type size() const noexcept
    {
        return size_;
    }
    CANN_ASC_STL_API constexpr size_type size_bytes() const noexcept
    {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(
            size_ <= static_cast<size_type>(-1) / sizeof(T), "span byte size is not representable");
        return size_ * sizeof(T);
    }
    CANN_ASC_STL_API constexpr bool empty() const noexcept
    {
        return size_ == 0;
    }
    CANN_ASC_STL_API constexpr CANN_ASC_STL_DETAIL_MEMORY_GM T& operator[](size_type index) const noexcept
    {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(index < size_, "span index out of range");
        return data_[index];
    }
    // Slicing is fail-closed like the rest of the memory layer: a count or
    // offset outside [0, size()] yields an empty span instead of a wrapped
    // pointer, both on host and device compilation.
    CANN_ASC_STL_API constexpr gm_span first(size_type count) const noexcept
    {
        return count > size_ ? gm_span{} : gm_span{data_, count};
    }
    CANN_ASC_STL_API constexpr gm_span last(size_type count) const noexcept
    {
        return count > size_ ? gm_span{} : gm_span{data_ + size_ - count, count};
    }
    CANN_ASC_STL_API constexpr gm_span subspan(size_type offset, size_type count) const noexcept
    {
        return offset > size_ || count > size_ - offset ? gm_span{} : gm_span{data_ + offset, count};
    }

private:
    pointer data_{};
    size_type size_{};
};

#if !CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
template <class T>
class ub_span {
public:
    using element_type = T;
    using pointer = CANN_ASC_STL_DETAIL_MEMORY_UB T*;
    using size_type = __SIZE_TYPE__;

    CANN_ASC_STL_API constexpr ub_span() noexcept = default;
    CANN_ASC_STL_API constexpr ub_span(pointer data, size_type size) noexcept : data_(data), size_(size)
    {}

    CANN_ASC_STL_API constexpr pointer data() const noexcept
    {
        return data_;
    }
    CANN_ASC_STL_API constexpr size_type size() const noexcept
    {
        return size_;
    }
    CANN_ASC_STL_API constexpr size_type size_bytes() const noexcept
    {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(
            size_ <= static_cast<size_type>(-1) / sizeof(T), "span byte size is not representable");
        return size_ * sizeof(T);
    }
    CANN_ASC_STL_API constexpr bool empty() const noexcept
    {
        return size_ == 0;
    }
    CANN_ASC_STL_API constexpr CANN_ASC_STL_DETAIL_MEMORY_UB T& operator[](size_type index) const noexcept
    {
        CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(index < size_, "span index out of range");
        return data_[index];
    }
    // Slicing is fail-closed exactly as gm_span.
    CANN_ASC_STL_API constexpr ub_span first(size_type count) const noexcept
    {
        return count > size_ ? ub_span{} : ub_span{data_, count};
    }
    CANN_ASC_STL_API constexpr ub_span last(size_type count) const noexcept
    {
        return count > size_ ? ub_span{} : ub_span{data_ + size_ - count, count};
    }
    CANN_ASC_STL_API constexpr ub_span subspan(size_type offset, size_type count) const noexcept
    {
        return offset > size_ || count > size_ - offset ? ub_span{} : ub_span{data_ + offset, count};
    }

private:
    pointer data_{};
    size_type size_{};
};

#endif

}  // namespace asc

#undef CANN_ASC_STL_DETAIL_MEMORY_GM
#undef CANN_ASC_STL_DETAIL_MEMORY_UB

#endif  // asc_stl_lib_guard_detail_memory_compat_views_h
