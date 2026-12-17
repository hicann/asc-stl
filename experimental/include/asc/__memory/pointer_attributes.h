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

#ifndef asc_stl_lib_experimental_memory_pointer_attributes_h
#define asc_stl_lib_experimental_memory_pointer_attributes_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "../__detail/status.h"
#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include <asc/std/optional>
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(asc_stl_lib_experimental_enable_acl) && \
    asc_stl_lib_experimental_enable_acl
#include <acl/acl.h>
#endif

namespace asc {

enum class pointer_location { unknown = 0, host = 1, device = 2, unregistered = 3, managed = 4, host_numa = 5 };

struct allocation_range {
    const void* base = nullptr;
    asc::std::size_t size_bytes = 0;
};

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()

struct pointer_attributes {
    pointer_attributes() noexcept = default;
    pointer_location location() const noexcept
    {
        return location_;
    }
    asc::std::optional<asc::std::uint32_t> device_id() const noexcept
    {
        return location_ == pointer_location::device ? id_ : asc::std::optional<asc::std::uint32_t>{};
    }
    asc::std::optional<asc::std::uint32_t> numa_node() const noexcept
    {
        return location_ == pointer_location::host_numa ? id_ : asc::std::optional<asc::std::uint32_t>{};
    }
    asc::std::optional<asc::std::size_t> page_size() const noexcept
    {
        return page_size_;
    }
    result<allocation_range> allocation() const
    {
        return allocation_;
    }

private:
    pointer_location location_ = pointer_location::unknown;
    asc::std::optional<asc::std::uint32_t> id_;
    asc::std::optional<asc::std::size_t> page_size_;
    result<allocation_range> allocation_{asc::std::unexpected(status(execution_errc::unsupported))};

    friend status query_pointer_attributes(const void*, pointer_attributes&);
};

inline status query_pointer_attributes(const void* pointer, pointer_attributes& output)
{
    if (pointer == nullptr) {
        return status(execution_errc::invalid_argument);
    }
#if defined(asc_stl_lib_experimental_enable_acl) && asc_stl_lib_experimental_enable_acl
    aclrtPtrAttributes attributes{};
    const auto query = aclrtPointerGetAttributes(pointer, &attributes);
    if (query != ACL_SUCCESS) {
        return status(execution_errc::backend_error, query);
    }

    pointer_attributes snapshot;
    switch (attributes.location.type) {
        case ACL_MEM_LOCATION_TYPE_HOST:
            snapshot.location_ = pointer_location::host;
            break;
        case ACL_MEM_LOCATION_TYPE_DEVICE:
            snapshot.location_ = pointer_location::device;
            break;
        case ACL_MEM_LOCATION_TYPE_UNREGISTERED:
            snapshot.location_ = pointer_location::unregistered;
            break;
        case ACL_MEM_LOCATION_TYPE_MANAGED:
            snapshot.location_ = pointer_location::managed;
            break;
        case ACL_MEM_LOCATION_TYPE_HOST_NUMA:
            snapshot.location_ = pointer_location::host_numa;
            break;
        default:
            return status(execution_errc::unsupported);
    }
    if (snapshot.location_ == pointer_location::device || snapshot.location_ == pointer_location::host_numa) {
        snapshot.id_ = static_cast<asc::std::uint32_t>(attributes.location.id);
    }
    if (attributes.pageSize != 0) {
        snapshot.page_size_ = attributes.pageSize;
    }
    if (snapshot.location_ == pointer_location::host || snapshot.location_ == pointer_location::device ||
        snapshot.location_ == pointer_location::host_numa) {
        void* base = nullptr;
        asc::std::size_t bytes = 0;
        const auto range = aclrtMemGetAddressRange(const_cast<void*>(pointer), &base, &bytes);
        if (range == ACL_SUCCESS) {
            snapshot.allocation_ = allocation_range{base, bytes};
        } else {
            snapshot.allocation_ = asc::std::unexpected(status(execution_errc::backend_error, range));
        }
    }
    output = snapshot;
    return {};
#else
    (void)output;
    return status(execution_errc::unsupported);
#endif
}
#else
struct pointer_attributes;
#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_memory_pointer_attributes_h
