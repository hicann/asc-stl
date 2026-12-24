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
#ifndef asc_stl_lib_guard_std_detail_utility_convert_to_integral_h
#define asc_stl_lib_guard_std_detail_utility_convert_to_integral_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_enum.h>
#include <asc/std/__type_traits/is_floating_point.h>
#include <asc/std/__type_traits/underlying_type.h>

// <asc/__config> does not define asc_stl_lib_detail_has_int128; provide a
// minimal equivalent here, #ifndef-guarded against a future definition.
#ifndef asc_stl_lib_detail_has_int128
#if !defined(asc_stl_lib_disable_int128_support) && defined(__linux__) && defined(__SIZEOF_INT128__)
#define asc_stl_lib_detail_has_int128() 1
#else
#define asc_stl_lib_detail_has_int128() 0
#endif
#endif  // asc_stl_lib_detail_has_int128

CANN_ASC_STL_BEGIN_NAMESPACE

CANN_ASC_STL_API constexpr int __convert_to_integral(int value)
{
    return value;
}

CANN_ASC_STL_API constexpr unsigned __convert_to_integral(unsigned value)
{
    return value;
}

CANN_ASC_STL_API constexpr long __convert_to_integral(long value)
{
    return value;
}

CANN_ASC_STL_API constexpr unsigned long __convert_to_integral(unsigned long value)
{
    return value;
}

CANN_ASC_STL_API constexpr long long __convert_to_integral(long long value)
{
    return value;
}

CANN_ASC_STL_API constexpr unsigned long long __convert_to_integral(unsigned long long value)
{
    return value;
}

template <class Fp>
CANN_ASC_STL_API constexpr enable_if_t<is_floating_point_v<Fp>, long long> __convert_to_integral(Fp value)
{
    return value;
}

#if asc_stl_lib_detail_has_int128()
CANN_ASC_STL_API constexpr __int128_t __convert_to_integral(__int128_t value)
{
    return value;
}

CANN_ASC_STL_API constexpr __uint128_t __convert_to_integral(__uint128_t value)
{
    return value;
}
#endif  // asc_stl_lib_detail_has_int128()

template <class T, bool = is_enum_v<T>>
struct __sfinae_underlying_type {
    using type = typename underlying_type<T>::type;
    using __promoted_type = decltype(static_cast<type>(1) + 0);
};

template <class T>
struct __sfinae_underlying_type<T, false> {};

template <class T>
CANN_ASC_STL_API constexpr typename __sfinae_underlying_type<T>::__promoted_type __convert_to_integral(T value)
{
    return value;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_utility_convert_to_integral_h
