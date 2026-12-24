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

#ifndef asc_stl_lib_guard_detail_execution_status_h
#define asc_stl_lib_guard_detail_execution_status_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

namespace asc {

enum class execution_errc : int {
    success = 0,
    invalid_argument = 1,
    insufficient_storage = 2,
    backend_error = 3,
    unsupported = 4,
    resource_exhausted = 5,
    timeout = 6,
};

// Pure-SIMT translation units construct status values in both host launch code and kernels.
#if defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
#define asc_stl_lib_detail_status_hd __host__ __aicore__
#else
#define asc_stl_lib_detail_status_hd asc_stl_lib_host_device
#endif

class [[nodiscard]] execution_status {
public:
    asc_stl_lib_detail_status_hd constexpr execution_status() noexcept = default;
    asc_stl_lib_detail_status_hd constexpr explicit execution_status(execution_errc code, int native_code = 0) noexcept
        : code_(code), native_code_(code == execution_errc::backend_error ? native_code : 0)
    {}

    asc_stl_lib_detail_status_hd constexpr bool success() const noexcept
    {
        return code_ == execution_errc::success;
    }
    asc_stl_lib_detail_status_hd constexpr execution_errc code() const noexcept
    {
        return code_;
    }
    asc_stl_lib_detail_status_hd constexpr int native_code() const noexcept
    {
        return native_code_;
    }

private:
    execution_errc code_{execution_errc::success};
    int native_code_{};
};

#undef asc_stl_lib_detail_status_hd

}  // namespace asc

#endif  // asc_stl_lib_guard_detail_execution_status_h
