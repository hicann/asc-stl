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

#ifndef asc_stl_lib_guard_std_detail_cstdlib_abs_h
#define asc_stl_lib_guard_std_detail_cstdlib_abs_h

#include <asc/__detail/assert.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

CANN_ASC_STL_BEGIN_NAMESPACE

CANN_ASC_STL_API constexpr int abs(int value) noexcept
{
    CANN_ASC_STL_DETAIL_ASSERT(value >= -__INT_MAX__, "absolute value is not representable");
    return (value < 0) ? -value : value;
}

CANN_ASC_STL_API constexpr long labs(long value) noexcept
{
    CANN_ASC_STL_DETAIL_ASSERT(value >= -__LONG_MAX__, "absolute value is not representable");
    return (value < 0l) ? -value : value;
}

CANN_ASC_STL_API constexpr long abs(long value) noexcept
{
    return ::asc::std::labs(value);
}

CANN_ASC_STL_API constexpr long long llabs(long long value) noexcept
{
    CANN_ASC_STL_DETAIL_ASSERT(value >= -__LONG_LONG_MAX__, "absolute value is not representable");
    return (value < 0ll) ? -value : value;
}

CANN_ASC_STL_API constexpr long long abs(long long value) noexcept
{
    return ::asc::std::llabs(value);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cstdlib_abs_h
