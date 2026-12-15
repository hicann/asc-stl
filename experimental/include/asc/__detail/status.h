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

#ifndef asc_stl_lib_experimental_detail_status_h
#define asc_stl_lib_experimental_detail_status_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/__execution/status.h>
#include <asc/std/expected>

namespace asc {

using errc [[deprecated("use asc::execution_errc")]] = execution_errc;
using status = execution_status;

template <class T>
using result = asc::std::expected<T, status>;

CANN_ASC_STL_HOST inline const char* status_message(execution_errc code) noexcept
{
    switch (code) {
        case execution_errc::success:
            return "success";
        case execution_errc::invalid_argument:
            return "invalid argument";
        case execution_errc::insufficient_storage:
            return "insufficient storage";
        case execution_errc::backend_error:
            return "native backend error";
        case execution_errc::unsupported:
            return "unsupported operation";
        case execution_errc::resource_exhausted:
            return "resource exhausted";
        case execution_errc::timeout:
            return "timeout";
    }
    return "unknown execution error";
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_detail_status_h
