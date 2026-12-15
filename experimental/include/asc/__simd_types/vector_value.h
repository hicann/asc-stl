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

#ifndef asc_stl_lib_experimental_simd_types_vector_value_h
#define asc_stl_lib_experimental_simd_types_vector_value_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "native_register.h"

namespace asc {
#if asc_stl_lib_experimental_simd_types_registers

template <class T>
class vector_value {
    detail::native_register_t<T> lanes_;
    friend struct detail::register_access;
};

class vector_mask {
    vector_bool lanes_;
    friend struct detail::register_access;
};

namespace detail {

struct register_access {
    template <class T>
    __simd_callee__ static vector_value<T> make(detail::native_register_t<T> lanes) noexcept
    {
        vector_value<T> value;
        value.lanes_ = lanes;
        return value;
    }

    template <class T>
    __simd_callee__ static detail::native_register_t<T> get(vector_value<T> value) noexcept
    {
        return value.lanes_;
    }

    __simd_callee__ static vector_mask make_mask(vector_bool lanes) noexcept
    {
        vector_mask value;
        value.lanes_ = lanes;
        return value;
    }

    __simd_callee__ static vector_bool get(vector_mask value) noexcept
    {
        return value.lanes_;
    }
};

}  // namespace detail
#endif
}  // namespace asc

#endif  // asc_stl_lib_experimental_simd_types_vector_value_h
