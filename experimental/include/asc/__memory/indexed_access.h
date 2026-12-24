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

#ifndef asc_stl_lib_experimental_memory_indexed_access_h
#define asc_stl_lib_experimental_memory_indexed_access_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/span>
#include <asc/std/type_traits>
#include "../__detail/status.h"

namespace asc {
#if asc_stl_lib_detail_simd_compilation()

template <class T, class Index>
__aicore__ inline status gather(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept
{
    static_assert(asc::std::is_integral_v<Index>, "gather requires integer indices");
    if (dst.size() < indices.size()) {
        return status(execution_errc::insufficient_storage);
    }
    for (asc::std::size_t i = 0; i < indices.size(); ++i) {
        const auto index = indices[i];
        if (index < 0 || static_cast<asc::std::size_t>(index) >= src.size()) {
            return status(execution_errc::invalid_argument);
        }
    }
    for (asc::std::size_t i = 0; i < indices.size(); ++i) {
        dst[i] = src[indices[i]];
    }
    return {};
}

template <class T, class Index>
__aicore__ inline status scatter(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept
{
    static_assert(asc::std::is_integral_v<Index>, "scatter requires integer indices");
    if (src.size() < indices.size()) {
        return status(execution_errc::insufficient_storage);
    }
    for (asc::std::size_t i = 0; i < indices.size(); ++i) {
        const auto index = indices[i];
        if (index < 0 || static_cast<asc::std::size_t>(index) >= dst.size()) {
            return status(execution_errc::invalid_argument);
        }
        for (asc::std::size_t j = 0; j < i; ++j) {
            if (indices[j] == index) {
                return status(execution_errc::invalid_argument);
            }
        }
    }
    for (asc::std::size_t i = 0; i < indices.size(); ++i) {
        dst[indices[i]] = src[i];
    }
    return {};
}
#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_memory_indexed_access_h
