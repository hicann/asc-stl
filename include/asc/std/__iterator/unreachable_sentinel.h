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

#ifndef asc_stl_lib_guard_std_detail_iterator_unreachable_sentinel_h
#define asc_stl_lib_guard_std_detail_iterator_unreachable_sentinel_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__iterator/concepts.h>

CANN_ASC_STL_BEGIN_NAMESPACE

struct unreachable_sentinel_t {
    template <class Iter>
    friend CANN_ASC_STL_API constexpr bool operator==(const Iter&, unreachable_sentinel_t) noexcept
    {
        return false;
    }
    template <class Iter>
    friend CANN_ASC_STL_API constexpr bool operator==(unreachable_sentinel_t, const Iter&) noexcept
    {
        return false;
    }
    template <class Iter>
    friend CANN_ASC_STL_API constexpr bool operator!=(const Iter&, unreachable_sentinel_t) noexcept
    {
        return true;
    }
    template <class Iter>
    friend CANN_ASC_STL_API constexpr bool operator!=(unreachable_sentinel_t, const Iter&) noexcept
    {
        return true;
    }
};

inline constexpr unreachable_sentinel_t unreachable_sentinel{};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_iterator_unreachable_sentinel_h
