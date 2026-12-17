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

#include <asc/execution>
#include <asc/memory>
#include <asc/std/algorithm>
#include <asc/std/span>

#ifndef asc_stl_lib_experimental_memory
#error "Expected the experimental <asc/memory>"
#endif

static_assert(asc::is_aligned(15, 3) && !asc::is_aligned(-15, 3));
static_assert(asc::status{}.success());
static_assert(asc::status(asc::execution_errc::backend_error, 71).native_code() == 71);
static_assert(asc::status(asc::execution_errc::invalid_argument, 71).native_code() == 0);

int main()
{
    alignas(32) int storage[4]{1, 2, 3, 4};
    asc::std::span fixed(storage);
    asc::std::span view(storage + 0, fixed.size());
    static_assert(decltype(fixed)::extent == 4);
    static_assert(asc::std::is_same_v<decltype(view), asc::std::span<int>>);
    const asc::std::span<const int> borrowed = view;
    if (borrowed.data() != storage || borrowed.size_bytes() != sizeof(storage) || borrowed.first(2).size() != 2 ||
        !borrowed.subspan(4, 0).empty() || !asc::is_aligned(storage, 32)) {
        return 1;
    }

    const asc::temporary_storage_ref scratch(storage, sizeof(storage), asc::memory_space::host);
    if (scratch.data() != storage || scratch.size_bytes() != sizeof(storage)) {
        return 1;
    }

    asc::pointer_attributes attributes;
    if (asc::query_pointer_attributes(nullptr, attributes).code() != asc::execution_errc::invalid_argument) {
        return 1;
    }
#if !defined(asc_stl_lib_experimental_enable_acl) || !asc_stl_lib_experimental_enable_acl
    if (asc::query_pointer_attributes(storage, attributes).code() != asc::execution_errc::unsupported) {
        return 1;
    }
#endif
    const bool defaults = attributes.location() == asc::pointer_location::unknown && !attributes.device_id() &&
        !attributes.page_size() && !attributes.allocation();
    return defaults ? 0 : 1;
}

// A backend diagnostic survives the public header and extension include order.
static_assert(asc::execution_status(asc::execution_errc::backend_error, -17).native_code() == -17);
static_assert(asc::execution_status(asc::execution_errc::insufficient_storage, -17).native_code() == 0);
static_assert(!asc::execution_status(asc::execution_errc::timeout).success());
