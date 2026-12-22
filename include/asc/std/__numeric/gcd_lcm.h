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

#ifndef asc_stl_lib_guard_std_detail_numeric_gcd_lcm_h
#define asc_stl_lib_guard_std_detail_numeric_gcd_lcm_h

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
#include <asc/std/__cmath/uabs.h>
#include <asc/std/__type_traits/common_type.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/is_signed.h>
#include <asc/std/__type_traits/make_unsigned.h>
#include <asc/std/__type_traits/remove_cv.h>
#include <asc/std/limits>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
CANN_ASC_STL_API constexpr T __gcd_unsigned(T left, T right)
{
    // AI Core does not support recursive function calls. Euclid's iterative
    // form preserves the same result and is valid in constant evaluation.
    while (right != 0) {
        const T remainder = left % right;
        left = right;
        right = remainder;
    }
    return left;
}

template <class Result, class T>
CANN_ASC_STL_API constexpr make_unsigned_t<Result> __gcd_magnitude(T value)
{
    using unsigned_type = make_unsigned_t<Result>;
    const auto magnitude = static_cast<unsigned_type>(::asc::std::__uabs(value));
    CANN_ASC_STL_DETAIL_ASSERT(magnitude <= static_cast<unsigned_type>((numeric_limits<Result>::max)()),
        "gcd/lcm: argument magnitude must be representable in the common type");
    return magnitude;
}

template <class T, class U>
CANN_ASC_STL_API constexpr common_type_t<T, U> gcd(T left, U right)
{
    static_assert(is_integral_v<T> && is_integral_v<U>, "gcd arguments must be integral");
    static_assert(!is_same_v<remove_cv_t<T>, bool> && !is_same_v<remove_cv_t<U>, bool>, "gcd arguments cannot be bool");
    using result_type = common_type_t<T, U>;
    return static_cast<result_type>(__gcd_unsigned(
        ::asc::std::__gcd_magnitude<result_type>(left), ::asc::std::__gcd_magnitude<result_type>(right)));
}

template <class T, class U>
CANN_ASC_STL_API constexpr common_type_t<T, U> lcm(T left, U right)
{
    static_assert(is_integral_v<T> && is_integral_v<U>, "lcm arguments must be integral");
    static_assert(!is_same_v<remove_cv_t<T>, bool> && !is_same_v<remove_cv_t<U>, bool>, "lcm arguments cannot be bool");
    using result_type = common_type_t<T, U>;
    // Both magnitudes must fit even when the other operand is zero.
    using unsigned_type = make_unsigned_t<result_type>;
    const unsigned_type left_abs = ::asc::std::__gcd_magnitude<result_type>(left);
    const unsigned_type right_magnitude = ::asc::std::__gcd_magnitude<result_type>(right);
    if (left_abs == 0 || right_magnitude == 0) {
        return 0;
    }
    const unsigned_type left_magnitude = left_abs / __gcd_unsigned(left_abs, right_magnitude);
    [[maybe_unused]] const unsigned_type limit =
        static_cast<unsigned_type>(numeric_limits<result_type>::max());  // NOLINT(build/include_what_you_use)
    CANN_ASC_STL_DETAIL_ASSERT(limit / left_magnitude >= right_magnitude, "Overflow in lcm");
    return static_cast<result_type>(left_magnitude * right_magnitude);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_gcd_lcm_h
