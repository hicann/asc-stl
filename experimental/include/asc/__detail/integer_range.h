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

#ifndef asc_stl_lib_experimental_detail_integer_range_h
#define asc_stl_lib_experimental_detail_integer_range_h

#include "compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "config.h"
#include <asc/std/limits>
#include <asc/std/type_traits>

namespace asc {
namespace detail {

template <class Signed>
asc_stl_lib_experimental_host_device constexpr auto magnitude(Signed stride) noexcept
{
    using Unsigned = asc::std::make_unsigned_t<Signed>;
    return stride < 0 ? static_cast<Unsigned>(Unsigned(0) - Unsigned(stride)) : static_cast<Unsigned>(stride);
}

template <class Index, class Value>
asc_stl_lib_experimental_host_device constexpr bool representable(Value value) noexcept
{
    static_assert(asc::std::is_integral_v<Index> && asc::std::is_integral_v<Value>);
    if constexpr (asc::std::is_signed_v<Value>) {
        if (value < 0) {
            return asc::std::is_signed_v<Index> &&
                static_cast<long long>(value) >= static_cast<long long>((asc::std::numeric_limits<Index>::min)());
        }
    }
    return static_cast<unsigned long long>(value) <=
        static_cast<unsigned long long>((asc::std::numeric_limits<Index>::max)());
}

}  // namespace detail
}  // namespace asc

#endif  // asc_stl_lib_experimental_detail_integer_range_h
