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

#ifndef asc_stl_lib_experimental_numeric_cast_h
#define asc_stl_lib_experimental_numeric_cast_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/numeric_types>
#include "../__detail/integer_range.h"
#include "../__detail/integer.h"
#include "../__detail/elements.h"
#include "../__detail/status.h"
#if asc_stl_lib_experimental_device
#include <simt_api/math_functions.h>
#endif

namespace asc {

#if asc_stl_lib_experimental_device
template <class To, rounding_mode R = rounding_mode::nearest_even, class From>
asc_stl_lib_experimental_simt_fn inline To rounded_cast(From value) noexcept
{
    if constexpr (asc::std::is_integral_v<To> && asc::std::is_floating_point_v<From>) {
        if constexpr (R == rounding_mode::toward_positive) {
            return static_cast<To>(::ceilf(value));
        } else if constexpr (R == rounding_mode::toward_negative) {
            return static_cast<To>(::floorf(value));
        } else if constexpr (R == rounding_mode::nearest_even) {
            return static_cast<To>(::nearbyintf(value));
        }
    }
    return static_cast<To>(value);
}
#endif

#if asc_stl_lib_experimental_registers

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none,
    class From>
__aicore__ inline execution_status vector_cast(
    asc::std::span<asc_stl_lib_simt_ubuf To> dst, asc::std::span<asc_stl_lib_simt_ubuf const From> src) noexcept
{
    if constexpr (is_numeric_conversion_supported_v<To, From, R, S>) {
        detail::map_unary(dst, src, [](From value) __aicore__ { return numeric_convert<To, R, S>(value); });
    } else if constexpr (detail::standard_integer<To> && detail::standard_integer<From>) {
        detail::map_unary(dst, src, [](From value) __aicore__ {
            if constexpr (S == saturation_mode::finite) {
                if (!detail::representable<To>(value)) {
                    return value < 0 ? (asc::std::numeric_limits<To>::lowest)() : (asc::std::numeric_limits<To>::max)();
                }
            }
            return static_cast<To>(value);
        });
    } else {
        return execution_status(execution_errc::unsupported);
    }
    return {};
}

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_cast_h
