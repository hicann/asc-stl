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

#ifndef asc_stl_lib_guard_std_detail_cinttypes_integer_intmax_h
#define asc_stl_lib_guard_std_detail_cinttypes_integer_intmax_h

#include <asc/__detail/assert.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

// Implementation root for the later public <asc/std/cinttypes>: the intmax
// vocabulary (intmax_t/uintmax_t/imaxdiv_t plus imaxabs/imaxdiv) and its
// helpers live here so the facade stays a pure forwarding unit. The
// arithmetic is pure integer with no runtime dependency, so it stays valid
// in every execution space.

CANN_ASC_STL_BEGIN_NAMESPACE

namespace detail {

CANN_ASC_STL_API constexpr __INTMAX_TYPE__ intmax_max() noexcept
{
    return static_cast<__INTMAX_TYPE__>(~static_cast<__UINTMAX_TYPE__>(0) >> 1);
}

CANN_ASC_STL_API constexpr __INTMAX_TYPE__ intmax_min() noexcept
{
    return ~intmax_max();
}

CANN_ASC_STL_API constexpr __INTMAX_TYPE__ intmax_abs(__INTMAX_TYPE__ value) noexcept
{
    CANN_ASC_STL_DETAIL_ASSERT(value != intmax_min(), "absolute value is not representable");
    return value < 0 ? -value : value;
}

CANN_ASC_STL_API constexpr bool intmax_abs_representable(__INTMAX_TYPE__ value) noexcept
{
    return value != intmax_min();
}

}  // namespace detail

using intmax_t = __INTMAX_TYPE__;
using uintmax_t = __UINTMAX_TYPE__;
struct imaxdiv_t {
    intmax_t quot;
    intmax_t rem;
};
CANN_ASC_STL_API constexpr intmax_t imaxabs(intmax_t value) noexcept
{
    return ::asc::std::detail::intmax_abs(value);
}
CANN_ASC_STL_API constexpr imaxdiv_t imaxdiv(intmax_t numerator, intmax_t denominator) noexcept
{
    CANN_ASC_STL_DETAIL_ASSERT(denominator != 0, "division by zero");
    CANN_ASC_STL_DETAIL_ASSERT(denominator != -1 || numerator != detail::intmax_min(), "quotient is not representable");
    // Retain the existing device guard when diagnostics are disabled.
    const intmax_t divisor = denominator == intmax_t(0) ? intmax_t(1) : denominator;
    return {numerator / divisor, numerator % divisor};
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_cinttypes_integer_intmax_h
