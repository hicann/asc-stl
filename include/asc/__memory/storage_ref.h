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

#ifndef asc_stl_lib_guard_detail_memory_storage_ref_h
#define asc_stl_lib_guard_detail_memory_storage_ref_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

namespace asc {

#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API __host__ __aicore__ CANN_ASC_STL_DETAIL_VISIBILITY_HIDDEN inline
#else
#define CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API CANN_ASC_STL_API
#endif

enum class memory_space { host, global, unified_buffer, local };

class temporary_storage_ref {
public:
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr temporary_storage_ref() noexcept = default;
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr temporary_storage_ref(
        void* data, __SIZE_TYPE__ size, memory_space space) noexcept
        : data_(data), size_(size), space_(space)
    {}
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr void* data() const noexcept
    {
        return data_;
    }
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr __SIZE_TYPE__ size_bytes() const noexcept
    {
        return size_;
    }
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr memory_space space() const noexcept
    {
        return space_;
    }
    CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API constexpr bool empty() const noexcept
    {
        return size_ == 0;
    }

private:
    void* data_{};
    __SIZE_TYPE__ size_{};
    memory_space space_{memory_space::local};
};

}  // namespace asc

#undef CANN_ASC_STL_DETAIL_TEMPORARY_STORAGE_API

#endif  // asc_stl_lib_guard_detail_memory_storage_ref_h
