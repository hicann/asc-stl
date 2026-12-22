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

#ifndef asc_stl_lib_guard_std_detail_format_formatters_int_h
#define asc_stl_lib_guard_std_detail_format_formatters_int_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__format/format_integral.h>
#include <asc/std/__format/output_buffer.h>
#include <asc/std/__format/validation.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace __format_detail {
// Generic integral lane; bool, char, the character-sized integer types and
// pointers route to the dedicated write_argument overloads instead.
template <class T>
CANN_ASC_STL_API constexpr void write_argument(output_buffer& buffer, T value, unsigned int base, bool upper) noexcept
{
    static_assert(is_format_integer<T>::value,
        "ASC-STL format supports the standard integer types up to 64 bits; bool and char use their default "
        "presentation, and the wide character types and 128-bit integers are outside the registered subset");
    char digits[65]{};
    const __SIZE_TYPE__ count = integral_digits(digits, value, base, upper);
    for (__SIZE_TYPE__ index = 0; index < count; ++index) {
        buffer.put(digits[index]);
    }
}
}  // namespace __format_detail

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_format_formatters_int_h
