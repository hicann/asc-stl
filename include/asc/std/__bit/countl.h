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

#ifndef asc_stl_lib_guard_std_detail_bit_countl_h
#define asc_stl_lib_guard_std_detail_bit_countl_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__bit/bit_cast.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__type_traits/conditional.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/is_unsigned_integer.h>
#include <asc/std/cstdint>
#include <asc/std/limits>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
CANN_ASC_STL_API constexpr __unsigned_integer_result_t<T, int> countl_zero(T value) noexcept
{
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_clz) && \
    CANN_ASC_STL_DETAIL_HAS_BUILTIN(__builtin_clzll)
    constexpr int digits = numeric_limits<T>::digits;
    if constexpr (digits <= numeric_limits<unsigned long long>::digits) {
        if (value == 0) {
            return digits;
        }
        // The builtins count in their argument type; undo narrow-type promotion.
        if constexpr (digits <= numeric_limits<unsigned int>::digits) {
            return __builtin_clz(static_cast<unsigned int>(value)) - (numeric_limits<unsigned int>::digits - digits);
        } else {
            return __builtin_clzll(static_cast<unsigned long long>(value)) -
                (numeric_limits<unsigned long long>::digits - digits);
        }
    }
#endif
    int result = 0;
    T mask = static_cast<T>(T{1} << (numeric_limits<T>::digits - 1));  // NOLINT(build/include_what_you_use)
    while (mask != 0 && (value & mask) == 0) {
        ++result;
        mask = static_cast<T>(mask >> 1);
    }
    return result;
}
template <class T>
CANN_ASC_STL_API constexpr __unsigned_integer_result_t<T, int> countl_one(T value) noexcept
{
    return countl_zero(static_cast<T>(~value));
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_bit_countl_h
