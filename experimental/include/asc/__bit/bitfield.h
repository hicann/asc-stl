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

#ifndef asc_stl_lib_experimental_bit_bitfield_h
#define asc_stl_lib_experimental_bit_bitfield_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "word.h"
#include "../__detail/config.h"

namespace asc {

template <class T = asc::std::uint32_t, asc::std::enable_if_t<detail::bit_word<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr T bitmask(int start, int width) noexcept
{
    constexpr int bits = sizeof(T) * 8;
    if (start < 0 || start >= bits || width <= 0 || width > bits - start) {
        return 0;
    }
    return static_cast<T>((~T{0} >> (bits - width)) << start);
}

template <class T, asc::std::enable_if_t<detail::bit_word<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr T bitfield_extract(T value, int start, int width) noexcept
{
    const auto mask = bitmask<T>(start, width);
    return mask ? static_cast<T>((value & mask) >> start) : T{0};
}

template <class T, asc::std::enable_if_t<detail::bit_word<T>, int> = 0>
asc_stl_lib_experimental_host_device constexpr T bitfield_insert(T dst, T src, int start, int width) noexcept
{
    const auto mask = bitmask<T>(start, width);
    return mask ? static_cast<T>((dst & ~mask) | ((src << start) & mask)) : dst;
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_bit_bitfield_h
