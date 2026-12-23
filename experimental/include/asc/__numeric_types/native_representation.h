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

#ifndef asc_stl_lib_experimental_numeric_types_native_representation_h
#define asc_stl_lib_experimental_numeric_types_native_representation_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "storage.h"
#include <asc/std/bit>
#include <asc/std/__type_traits/is_trivially_copyable.h>

namespace asc {

namespace detail {

template <class T>
struct native_format {
    static constexpr bool has_native_type = false;
};

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
template <class T, class Native>
struct native_encoding {
    static constexpr bool has_native_type = true;
    using native_type = Native;

    CANN_ASC_STL_HOST_DEVICE static Native to(T value) noexcept
    {
        return asc::std::bit_cast<Native>(encoding_access::get(value));
    }

    CANN_ASC_STL_HOST_DEVICE static T from(const Native& value) noexcept
    {
        using Bits = decltype(encoding_access::get(T{}));
        return encoding_access::make<T>(asc::std::bit_cast<Bits>(value));
    }
};

template <>
struct native_format<float16> : native_encoding<float16, ::half> {};
template <>
struct native_format<bfloat16> : native_encoding<bfloat16, ::bfloat16_t> {};
template <>
struct native_format<float8_e4m3fn> : native_encoding<float8_e4m3fn, ::float8_e4m3_t> {};
template <>
struct native_format<float8_e5m2> : native_encoding<float8_e5m2, ::float8_e5m2_t> {};
template <>
struct native_format<float8_e8m0> : native_encoding<float8_e8m0, ::float8_e8m0_t> {};
template <>
struct native_format<hifloat8> : native_encoding<hifloat8, ::hifloat8_t> {};
template <>
struct native_format<float4_e1m2x2> : native_encoding<float4_e1m2x2, ::float4_e1m2x2_t> {};
template <>
struct native_format<float4_e2m1x2> : native_encoding<float4_e2m1x2, ::float4_e2m1x2_t> {};

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
// Newer SDKs expose a builtin. Older non-trivial wrappers expose a byte member.
template <class Native, bool = asc::std::is_trivially_copyable_v<Native>>
struct native_int4_pair : native_encoding<int4x2, Native> {};

template <class Native>
struct native_int4_pair<Native, false> {
    static constexpr bool has_native_type = true;
    using native_type = Native;

    CANN_ASC_STL_HOST_DEVICE static native_type to(int4x2 value) noexcept
    {
        native_type native;
        native.val = asc::std::bit_cast<decltype(native.val)>(encoding_access::get(value));
        return native;
    }

    CANN_ASC_STL_HOST_DEVICE static int4x2 from(const native_type& value) noexcept
    {
        return encoding_access::make<int4x2>(asc::std::bit_cast<asc::std::uint8_t>(value.val));
    }
};

template <>
struct native_format<int4x2> : native_int4_pair<::int4x2_t> {};
#endif
#endif

}  // namespace detail
}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_types_native_representation_h
