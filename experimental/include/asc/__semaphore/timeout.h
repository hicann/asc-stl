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

#ifndef asc_stl_lib_experimental_semaphore_timeout_h
#define asc_stl_lib_experimental_semaphore_timeout_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__chrono/time_point.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace asc::detail {

// Split the product into whole units and a remainder. Both factors can be
// 64-bit values, but the device does not require a 128-bit integer type.
struct semaphore_fraction {
    asc::std::uint64_t whole;
    asc::std::uint64_t remainder;
};

// fraction < Denominator <= INTMAX_MAX, so adding two remainders fits.
template <asc::std::uint64_t Factor, asc::std::uint64_t Denominator>
asc_stl_lib_experimental_host_device constexpr semaphore_fraction scale_semaphore_fraction(
    asc::std::uint64_t fraction) noexcept
{
    // Discard the divisions entirely for an invalid instantiation.
    if constexpr (Factor == 0 || Denominator == 0) {
        static_assert(Factor > 0, "scaling factor must be positive");
        static_assert(Denominator > 0, "scaling denominator must be positive");
    } else if (fraction <= asc::std::numeric_limits<asc::std::uint64_t>::max() / Factor) {
        const auto product = fraction * Factor;
        return {product / Denominator, product % Denominator};
    }
    semaphore_fraction result{0, 0};
    for (int bit = 62; bit >= 0; --bit) {
        result.whole *= 2;
        result.remainder *= 2;
        if (result.remainder >= Denominator) {
            result.remainder -= Denominator;
            ++result.whole;
        }
        if ((Factor >> bit) & 1) {
            result.remainder += fraction;
            if (result.remainder >= Denominator) {
                result.remainder -= Denominator;
                ++result.whole;
            }
        }
    }
    return result;
}

template <asc::std::intmax_t Frequency, class Rep, class Period>
asc_stl_lib_experimental_host_device constexpr asc::std::uint64_t semaphore_ticks(
    const asc::std::chrono::duration<Rep, Period>& interval) noexcept
{
    static_assert(Frequency > 0, "SIMT clock frequency must be positive");
    using ticks = asc::std::uint64_t;
    constexpr ticks limit = asc::std::numeric_limits<ticks>::max() / 2;
    if (!(interval.count() > 0)) {
        return 0;
    }
    if constexpr (asc::std::is_integral_v<Rep>) {
        const auto count = static_cast<ticks>(interval.count());
        constexpr ticks num = Period::num;
        constexpr ticks den = Period::den;
        // Separate whole seconds before scaling. Round up once, to a clock tick.
        const auto seconds = scale_semaphore_fraction<num, den>(count % den);
        if (count / den > (limit - seconds.whole) / num) {
            return limit;
        }
        const auto whole = (count / den) * num + seconds.whole;
        const auto subsecond = scale_semaphore_fraction<Frequency, den>(seconds.remainder);
        const auto extra = subsecond.whole + (subsecond.remainder != 0);
        return whole > (limit - extra) / Frequency ? limit : whole * Frequency + extra;
    } else {
        const auto scaled = interval.count() * (static_cast<Rep>(Period::num) / Period::den) * Frequency;
        if (scaled >= static_cast<Rep>(limit)) {
            return limit;
        }
        const auto whole = static_cast<ticks>(scaled);
        return whole + (whole == 0 || static_cast<Rep>(whole) < scaled);
    }
}

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_semaphore_timeout_h
