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

#ifndef asc_stl_lib_experimental_detail_checked_size_h
#define asc_stl_lib_experimental_detail_checked_size_h

#include "compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "config.h"
#include <asc/std/cstddef>
#include <asc/std/limits>

namespace asc::detail {

template <class U>
asc_stl_lib_experimental_host_device constexpr bool checked_add(U a, U b, U& result) noexcept
{
    if (b > (asc::std::numeric_limits<U>::max)() - a) {
        return false;
    }
    result = a + b;
    return true;
}

template <class U>
asc_stl_lib_experimental_host_device constexpr bool checked_multiply(U a, U b, U& result) noexcept
{
    if constexpr (asc_stl_lib_experimental_device && sizeof(U) == 8) {
        // Wide overflow checks must avoid the compiler's 128-bit multiply helper on Device.
        constexpr U word_mask = 0xffffffffu;
        const U a_hi = a >> 32;
        const U b_hi = b >> 32;
        if (a_hi != 0 && b_hi != 0) {
            return false;
        }
        const U a_lo = a & word_mask;
        const U b_lo = b & word_mask;
        const U low_product = a_lo * b_lo;
        const U cross_a = a_hi * b_lo;
        const U cross_b = a_lo * b_hi;
        if ((cross_a | cross_b) > word_mask) {
            return false;
        }
        const U high = (low_product >> 32) + cross_a + cross_b;
        if (high > word_mask) {
            return false;
        }
        result = (high << 32) | (low_product & word_mask);
    } else {
        if (a != 0 && b > (asc::std::numeric_limits<U>::max)() / a) {
            return false;
        }
        result = a * b;
    }
    return true;
}

template <class U>
asc_stl_lib_experimental_host_device constexpr U ceiling_divide(U n, U divisor) noexcept
{
    return n / divisor + (n % divisor != 0);
}

}  // namespace asc::detail

#endif  // asc_stl_lib_experimental_detail_checked_size_h
