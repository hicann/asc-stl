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

#ifndef asc_stl_lib_experimental_cmath_integers_h
#define asc_stl_lib_experimental_cmath_integers_h

#include <asc/__detail/compiler_config.h>

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__cmath/scalar.h>
#include "../__detail/config.h"
#include "../__detail/integer.h"
#include <asc/std/bit>

#include "../__detail/simt_precondition.h"

namespace asc {

template <class T, asc::std::enable_if_t<detail::standard_integer<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr asc::std::make_unsigned_t<T> unsigned_abs(T x) noexcept
{
    using U = asc::std::make_unsigned_t<T>;
    return x < 0 ? static_cast<U>(U{0} - U(x)) : U(x);
}

template <class T, asc::std::enable_if_t<detail::standard_integer<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr unsigned integer_log10(T x) noexcept
{
    detail::cmath_require(x > 0);
    unsigned result = 0;
    while (x >= 10) {
        x /= 10;
        ++result;
    }
    return result;
}

template <class T, asc::std::enable_if_t<detail::standard_integer<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr unsigned ceil_integer_log10(T x) noexcept
{
    detail::cmath_require(x > 0);
    return x > 1 ? integer_log10(static_cast<T>(x - 1)) + 1 : 0;
}

template <class T, asc::std::enable_if_t<detail::standard_integer<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr T round_down(T value, T multiple) noexcept
{
    detail::cmath_require(value >= 0 && multiple > 0);
    return static_cast<T>(value - value % multiple);
}

template <class T, asc::std::enable_if_t<detail::standard_integer<T> && asc::std::is_signed_v<T>, int> = 0>
CANN_ASC_STL_API constexpr T mul_hi(T a, T b) noexcept
{
    using U = asc::std::make_unsigned_t<T>;
    U high = asc::mul_hi(static_cast<U>(a), static_cast<U>(b));
    if (a < 0)
        high -= static_cast<U>(b);
    if (b < 0)
        high -= static_cast<U>(a);
    return asc::std::bit_cast<T>(high);
}

#if asc_stl_lib_experimental_device

template <class UInt>
class fixed_divisor {
    static_assert(asc::std::is_unsigned_v<UInt> && detail::standard_integer<UInt>);
    UInt divisor_;
    UInt reciprocal_;

    template <class U>
    friend asc_stl_lib_experimental_simt_fn U divide_by(U, const fixed_divisor<U>&) noexcept;
    template <class U>
    friend asc_stl_lib_experimental_simt_fn U remainder_by(U, const fixed_divisor<U>&) noexcept;

public:
    asc_stl_lib_experimental_simt_fn explicit fixed_divisor(UInt divisor) noexcept
        : divisor_(divisor), reciprocal_(divisor > 1 ? static_cast<UInt>(UInt(~UInt{0}) / divisor + 1) : 0)
    {
        asc_stl_lib_experimental_detail_simt_precondition(divisor != 0, "fixed_divisor requires a positive divisor");
    }
};

template <class UInt>
asc_stl_lib_experimental_simt_fn inline UInt divide_by(UInt value, const fixed_divisor<UInt>& divisor) noexcept
{
    if (divisor.divisor_ == 1) {
        return value;
    }
    const UInt approximate = asc::mul_hi(value, divisor.reciprocal_);
    const UInt product = static_cast<UInt>(static_cast<asc::std::uint64_t>(approximate) * divisor.divisor_);
    return static_cast<UInt>(approximate - (asc::mul_hi(approximate, divisor.divisor_) != 0 || product > value));
}

template <class UInt>
asc_stl_lib_experimental_simt_fn inline UInt remainder_by(UInt value, const fixed_divisor<UInt>& divisor) noexcept
{
    return static_cast<UInt>(value - divide_by(value, divisor) * divisor.divisor_);
}

asc_stl_lib_experimental_simt_fn inline float fast_divide(float x, float y) noexcept
{
    return x / y;
}

#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_cmath_integers_h
