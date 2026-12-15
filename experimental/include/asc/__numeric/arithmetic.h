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

#ifndef asc_stl_lib_experimental_numeric_arithmetic_h
#define asc_stl_lib_experimental_numeric_arithmetic_h

#include <asc/__detail/precondition.h>
#include <asc/std/limits>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/config.h"
#include <asc/std/type_traits>
#include <asc/std/cstdint>
#include <asc/std/bit>

namespace asc {
#if asc_stl_lib_experimental_registers

namespace detail {

enum class arithmetic_op { add, sub, multiply, divide };

template <arithmetic_op Op, class T>
__aicore__ T unchecked_arithmetic(T a, T b) noexcept
{
    if constexpr (Op == arithmetic_op::divide) {
        if constexpr (asc::std::is_integral_v<T>) {
            CANN_ASC_STL_DETAIL_PRECONDITION(b != 0, "integer division requires a nonzero divisor");
            if constexpr (asc::std::is_signed_v<T>) {
                CANN_ASC_STL_DETAIL_PRECONDITION(a != (asc::std::numeric_limits<T>::min)() || b != T{-1},
                    "integer quotient must be representable");
            }
        }
        return a / b;
    } else if constexpr (asc::std::is_integral_v<T>) {
        using Word = asc::std::make_unsigned_t<T>;
        const auto left = static_cast<asc::std::uint64_t>(static_cast<Word>(a));
        const auto right = static_cast<asc::std::uint64_t>(static_cast<Word>(b));
        const auto bits =
            Op == arithmetic_op::add ? left + right : (Op == arithmetic_op::sub ? left - right : left * right);
        return asc::std::bit_cast<T>(static_cast<Word>(bits));
    } else {
        return Op == arithmetic_op::add ? static_cast<T>(a + b) :
                                          (Op == arithmetic_op::sub ? static_cast<T>(a - b) : static_cast<T>(a * b));
    }
}

}  // namespace detail

#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_arithmetic_h
