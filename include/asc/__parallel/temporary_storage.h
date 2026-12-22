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

#ifndef asc_stl_lib_guard_detail_parallel_temporary_storage_h
#define asc_stl_lib_guard_detail_parallel_temporary_storage_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/execution>
#include <asc/execution.policy.h>
#include <asc/memory>

namespace asc::detail {

// Caller-owned scratch contract: submission never allocates and never
// synchronizes, so every byte of working memory an algorithm needs must
// already be reachable through the policy's temporary_storage_ref. Submission
// validates the stream, and typed views check the registered space and capacity.
// Parallelized algorithms (sort buffers, scan scratch, two-phase reduction
// partials) must route through this gate instead of introducing runtime
// allocation on the submit path.

CANN_ASC_STL_HOST_API execution_status validate_parallel_policy(device_policy policy) noexcept
{
    return policy.stream() ? execution_status{} : execution_status{execution_errc::invalid_argument};
}

CANN_ASC_STL_HOST_API execution_status require_temporary_storage(device_policy policy, __SIZE_TYPE__ bytes) noexcept
{
    execution_status status = validate_parallel_policy(policy);
    if (!status.success()) {
        return status;
    }
    temporary_storage_ref storage = policy.temporary_storage();
    if (storage.data() == nullptr || storage.space() != memory_space::global || storage.size_bytes() < bytes) {
        return execution_status{execution_errc::insufficient_storage};
    }
    return execution_status{};
}

// Returns space for count elements starting at or after the byte offset.
// On success, next_offset can be used as the start of the following region.
template <class T>
CANN_ASC_STL_HOST_API T* temporary_storage_pointer(device_policy policy, __SIZE_TYPE__ offset = 0,
    __SIZE_TYPE__ count = 1, __SIZE_TYPE__* next_offset = nullptr) noexcept
{
    temporary_storage_ref storage = policy.temporary_storage();
    const auto begin = reinterpret_cast<__UINTPTR_TYPE__>(storage.data());
    const __SIZE_TYPE__ capacity = storage.size_bytes();
    if (storage.data() == nullptr || storage.space() != memory_space::global || offset > capacity ||
        capacity > __UINTPTR_MAX__ - begin || count == 0) {
        return nullptr;
    }

    const __SIZE_TYPE__ alignment = alignof(T);
    const __SIZE_TYPE__ padding = (alignment - (begin + offset) % alignment) % alignment;
    const __SIZE_TYPE__ available = capacity - offset;
    if (padding > available || count > (available - padding) / sizeof(T)) {
        return nullptr;
    }
    const __SIZE_TYPE__ start = offset + padding;
    if (next_offset != nullptr) {
        *next_offset = start + count * sizeof(T);
    }
    return reinterpret_cast<T*>(begin + start);
}

}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_parallel_temporary_storage_h
