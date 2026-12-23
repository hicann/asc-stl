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

#ifndef asc_stl_lib_experimental_numeric_types_storage_h
#define asc_stl_lib_experimental_numeric_types_storage_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include <asc/std/cstdint>

namespace asc {

enum class rounding_mode { nearest_even = 0, toward_zero = 1, toward_positive = 2, toward_negative = 3 };
enum class saturation_mode { none = 0, finite = 1 };
enum class numeric_format {
    fp16 = 0,
    bf16 = 1,
    fp8_e4m3fn = 2,
    fp8_e5m2 = 3,
    fp8_e8m0 = 4,
    hif8 = 5,
    fp4_e2m1x2 = 6,
    fp4_e1m2x2 = 7,
    int4x2 = 8,
    int4 = 9,
    fp4_e2m1 = 10,
    fp4_e1m2 = 11
};

namespace detail {

struct encoding_access {
    template <class T, class Bits>
    CANN_ASC_STL_HOST_DEVICE static constexpr T make(Bits bits) noexcept
    {
        T value{};
        value.encoding_ = bits;
        return value;
    }

    template <class T>
    CANN_ASC_STL_HOST_DEVICE static constexpr auto get(T value) noexcept
    {
        return value.encoding_;
    }
};

}  // namespace detail

struct float16 {
private:
    asc::std::uint16_t encoding_;
    friend struct detail::encoding_access;
};

struct bfloat16 {
private:
    asc::std::uint16_t encoding_;
    friend struct detail::encoding_access;
};

struct float4_e1m2 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float4_e1m2x2 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float4_e2m1 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float4_e2m1x2 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float8_e4m3fn {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float8_e5m2 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct float8_e8m0 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct hifloat8 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct int4 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

struct int4x2 {
private:
    asc::std::uint8_t encoding_;
    friend struct detail::encoding_access;
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_numeric_types_storage_h
