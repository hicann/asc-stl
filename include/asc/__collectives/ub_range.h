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

#ifndef asc_stl_lib_guard_detail_collectives_ub_range_h
#define asc_stl_lib_guard_detail_collectives_ub_range_h

#include <asc/__detail/precondition.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__memory/compat_views.h>

namespace asc::detail {

#if !CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
template <class T>
CANN_ASC_STL_DEVICE_API T ub_reduce_add_impl(ub_span<const T> input) noexcept
{
    T result{};
    for (__SIZE_TYPE__ index = 0; index < input.size(); ++index) {
        result = result + input.data()[index];
    }
    return result;
}

template <class T>
CANN_ASC_STL_DEVICE_API T ub_reduce_min_impl(ub_span<const T> input) noexcept
{
    // The registered contract declares the min/max input nonempty; an empty
    // span is still handled defensively (value-initialized result, matching
    // ub_reduce_add_impl) instead of reading out of bounds.
    if (input.size() == 0) {
        return T{};
    }
    T result = input.data()[0];
    for (__SIZE_TYPE__ index = 1; index < input.size(); ++index) {
        if (input.data()[index] < result) {
            result = input.data()[index];
        }
    }
    return result;
}

template <class T>
CANN_ASC_STL_DEVICE_API T ub_reduce_max_impl(ub_span<const T> input) noexcept
{
    // Empty input: same defensive contract as ub_reduce_min_impl.
    if (input.size() == 0) {
        return T{};
    }
    T result = input.data()[0];
    for (__SIZE_TYPE__ index = 1; index < input.size(); ++index) {
        if (result < input.data()[index]) {
            result = input.data()[index];
        }
    }
    return result;
}

// Registered scan contract: the two ranges have equal size and may alias
// only by exact in-place equality.  In-place aliasing is safe for both scan
// directions here because every element is read before the same-index write.
// Matching sizes are a precondition. Retain the defensive bound for unchecked builds.
template <class T>
CANN_ASC_STL_DEVICE_API void ub_inclusive_scan_add_impl(ub_span<T> output, ub_span<const T> input) noexcept
{
    CANN_ASC_STL_DETAIL_PRECONDITION(input.size() == output.size(), "UB scan ranges must have equal length");
    const __SIZE_TYPE__ count = input.size() < output.size() ? input.size() : output.size();
    T prefix{};
    for (__SIZE_TYPE__ index = 0; index < count; ++index) {
        prefix = prefix + input.data()[index];
        output.data()[index] = prefix;
    }
}

template <class T>
CANN_ASC_STL_DEVICE_API void ub_exclusive_scan_add_impl(ub_span<T> output, ub_span<const T> input) noexcept
{
    CANN_ASC_STL_DETAIL_PRECONDITION(input.size() == output.size(), "UB scan ranges must have equal length");
    const __SIZE_TYPE__ count = input.size() < output.size() ? input.size() : output.size();
    T prefix{};
    for (__SIZE_TYPE__ index = 0; index < count; ++index) {
        const T value = input.data()[index];
        output.data()[index] = prefix;
        prefix = prefix + value;
    }
}
#endif

}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_collectives_ub_range_h
