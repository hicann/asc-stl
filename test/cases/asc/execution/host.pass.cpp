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

#include <asc/__parallel/temporary_storage.h>
#include <asc/execution>

namespace {
struct alignas(16) word {
    unsigned char bytes[16];
};

bool test_temporary_storage_layout()
{
    alignas(word) unsigned char bytes[64]{};
    const auto workspace = [](unsigned char* data, __SIZE_TYPE__ size) {
        return asc::execution::device.with_temporary_storage({data, size, asc::memory_space::global});
    };

    // The first aligned word starts at bytes + 16. Two words end at bytes + 48.
    const auto policy = workspace(bytes + 1, 47);
    __SIZE_TYPE__ next = 0;
    if (asc::detail::temporary_storage_pointer<word>(policy, 2, 2, &next) != reinterpret_cast<word*>(bytes + 16) ||
        next != 47 || asc::detail::temporary_storage_pointer<unsigned char>(policy, next) != nullptr) {
        return false;
    }
    if (asc::detail::temporary_storage_pointer<word>(workspace(bytes + 1, 46), 2, 2) != nullptr ||
        asc::detail::temporary_storage_pointer<word>(policy, 0, __SIZE_MAX__) != nullptr ||
        asc::detail::temporary_storage_pointer<word>(policy, __SIZE_MAX__) != nullptr) {
        return false;
    }

    const auto two_regions = workspace(bytes + 1, 48);
    if (asc::detail::temporary_storage_pointer<word>(two_regions, 0, 2, &next) == nullptr ||
        asc::detail::temporary_storage_pointer<unsigned char>(two_regions, next) != bytes + 48) {
        return false;
    }
    const auto host = asc::execution::device.with_temporary_storage({bytes, sizeof(bytes), asc::memory_space::host});
    return asc::detail::temporary_storage_pointer<word>(workspace(bytes, sizeof(word))) ==
        reinterpret_cast<word*>(bytes) &&
        asc::detail::temporary_storage_pointer<word>(workspace(nullptr, sizeof(word))) == nullptr &&
        asc::detail::temporary_storage_pointer<word>(host) == nullptr;
}
}  // namespace

int main()
{
    static_assert(__is_trivially_copyable(asc::execution_status));
    constexpr asc::execution_status success{};
    static_assert(success.success());
    static_assert(success.code() == asc::execution_errc::success);
    static_assert(success.native_code() == 0);
    constexpr asc::execution_status backend{asc::execution_errc::backend_error, 17};
    static_assert(!backend.success());
    static_assert(backend.native_code() == 17);
    static_assert(static_cast<int>(asc::execution_errc::backend_error) == 3);
    static_assert(!asc::execution_status(asc::execution_errc::unsupported).success());
    static_assert(asc::execution_status(asc::execution_errc::timeout, 17).native_code() == 0);
    static_assert(asc::execution_status(asc::execution_errc::resource_exhausted).code() ==
        asc::execution_errc::resource_exhausted);
    constexpr auto requirements = asc::require(asc::determinism::run_to_run);
    constexpr auto policy = asc::execution::device.require(requirements);
    static_assert(policy.requirements().determinism_value() == asc::determinism::run_to_run);
    return test_temporary_storage_layout() ? 0 : 1;
}
