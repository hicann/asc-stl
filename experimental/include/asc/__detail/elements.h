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

#ifndef asc_stl_lib_experimental_numeric_elements_h
#define asc_stl_lib_experimental_numeric_elements_h

#include <asc/__detail/precondition.h>
#include "compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/span>
#include "../__detail/config.h"
#include "status.h"
#if asc_stl_lib_experimental_simd
#include <kernel_operator.h>
#endif

#if asc_stl_lib_experimental_simd
namespace asc::detail {

template <class D, class T, class Operation>
__aicore__ inline void numeric_map_unary(asc::std::span<__ubuf__ D> dst, asc::std::span<__ubuf__ const T> input, Operation fn) noexcept
{
    if ASCEND_IS_AIC {
        CANN_ASC_STL_DETAIL_PRECONDITION(false, "elementwise operation requires AIV");
        return;
    }
    CANN_ASC_STL_DETAIL_PRECONDITION(dst.size() == input.size(), "elementwise lengths must match");
    for (asc::std::size_t i = 0; i < dst.size(); ++i) {
        dst[i] = static_cast<D>(fn(input[i]));
    }
}

template <class D, class T, class Operation>
__aicore__ inline void numeric_map_binary(asc::std::span<__ubuf__ D> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, Operation fn) noexcept
{
    if ASCEND_IS_AIC {
        CANN_ASC_STL_DETAIL_PRECONDITION(false, "elementwise operation requires AIV");
        return;
    }
    CANN_ASC_STL_DETAIL_PRECONDITION(dst.size() == x.size() && dst.size() == y.size(), "elementwise lengths must match");
    for (asc::std::size_t i = 0; i < dst.size(); ++i) {
        dst[i] = static_cast<D>(fn(x[i], y[i]));
    }
}

}  // namespace asc::detail
#endif

#endif  // asc_stl_lib_experimental_numeric_elements_h
