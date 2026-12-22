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
#ifndef asc_stl_lib_guard_std_detail_complex_arg_h
#define asc_stl_lib_guard_std_detail_complex_arg_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__cmath/inverse_trigonometric_functions.h>
#include <asc/std/__complex/complex.h>
#include <asc/std/__type_traits/is_integral.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
CANN_ASC_STL_NODISCARD
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
    // Keep the local complex reference in its caller on the BiSheng SIMT backend.
    CANN_ASC_STL_DETAIL_FORCE_INLINE
#endif
        CANN_ASC_STL_HOST_SIMT_API T
        arg(const complex<T>& value) noexcept
{
    return ::asc::std::atan2(value.imag(), value.real());
}
CANN_ASC_STL_NODISCARD CANN_ASC_STL_HOST_SIMT_API float arg(float value) noexcept
{
    return ::asc::std::atan2(0.0F, value);
}
CANN_ASC_STL_NODISCARD inline double arg(double value) noexcept
{
    return __builtin_atan2(0.0, value);
}
CANN_ASC_STL_NODISCARD inline long double arg(long double value) noexcept
{
    return __builtin_atan2l(0.0L, value);
}
template <class T>
CANN_ASC_STL_NODISCARD inline double arg(T value) noexcept
{
    static_assert(is_integral_v<T>, "scalar complex arg overload requires an integral type");
    return ::asc::std::arg(static_cast<double>(value));
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_complex_arg_h
