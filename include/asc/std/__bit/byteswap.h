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

#ifndef asc_stl_lib_guard_std_detail_bit_byteswap_h
#define asc_stl_lib_guard_std_detail_bit_byteswap_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_integral.h>
#include <asc/std/__type_traits/make_nbit_int.h>
#include <asc/std/__type_traits/make_unsigned.h>
#include <asc/std/__type_traits/remove_cv.h>
#include <asc/std/cstdint>
#include <asc/std/limits>

// On CANN 9.2 real hardware (aicore) __builtin_bswap yields correct values,
// but the CANN 9.0.0 dav vector-core (aiv) backend cannot select a runtime
// bswap of any width (16/32/64 all fail with "Cannot select", except on the
// constant-folding path). The builtins are therefore host-TU only; device TUs
// always take the portable shift loop (verified on hardware).
#if defined(__has_builtin) && !asc_stl_lib_detail_device_compilation()
#if __has_builtin(__builtin_bswap16)
#define asc_stl_lib_builtin_bswap16(__v) __builtin_bswap16(__v)
#endif
#if __has_builtin(__builtin_bswap32)
#define asc_stl_lib_builtin_bswap32(__v) __builtin_bswap32(__v)
#endif
#endif  // __has_builtin

// The shared <asc/__config> does not provide asc_stl_lib_detail_has_int128 /
// PRAGMA_UNROLL_FULL: inline minimal equivalents of their semantics, guarded
// by #ifndef so a future centralized definition wins.
#ifndef asc_stl_lib_detail_has_int128
#if !defined(asc_stl_lib_disable_int128_support) && defined(__linux__) && defined(__SIZEOF_INT128__)
#define asc_stl_lib_detail_has_int128() 1
#else
#define asc_stl_lib_detail_has_int128() 0
#endif
#endif  // asc_stl_lib_detail_has_int128
#ifndef asc_stl_lib_detail_pragma_unroll_full
#if asc_stl_lib_detail_device_compilation() || defined(__clang__)
#define asc_stl_lib_detail_pragma_unroll_full() _Pragma("unroll")
#elif defined(__GNUC__) && __GNUC__ >= 8
#define asc_stl_lib_detail_pragma_unroll_full() _Pragma("GCC unroll 65534")
#else
#define asc_stl_lib_detail_pragma_unroll_full()
#endif
#endif  // asc_stl_lib_detail_pragma_unroll_full

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
struct __byteswap_allowed {
    static constexpr bool value = is_integral_v<T>;
};
template <>
struct __byteswap_allowed<bool> {
    static constexpr bool value = false;
};

//! @brief Generic byte-order swap fallback: rebuilds the value with a per-byte
//! shift loop (constexpr, any width).
template <class _Tp>
[[nodiscard]] CANN_ASC_STL_API constexpr _Tp __byteswap_generic(_Tp __val) noexcept
{
    constexpr auto __shift = numeric_limits<uint8_t>::digits;
    _Tp __result{};
    asc_stl_lib_detail_pragma_unroll_full() for (__SIZE_TYPE__ __index = 0; __index < sizeof(_Tp); ++__index)
    {
        __result <<= __shift;
        __result |= _Tp(__val & _Tp(numeric_limits<uint8_t>::max()));  // NOLINT(build/include_what_you_use)
        __val >>= __shift;
    }
    return __result;
}

[[nodiscard]] CANN_ASC_STL_API constexpr uint16_t __byteswap_impl(uint16_t __val) noexcept
{
#if defined(asc_stl_lib_builtin_bswap16)
    return asc_stl_lib_builtin_bswap16(__val);
#else
    return ::asc::std::__byteswap_generic(__val);
#endif
}

[[nodiscard]] CANN_ASC_STL_API constexpr uint32_t __byteswap_impl(uint32_t __val) noexcept
{
#if defined(asc_stl_lib_builtin_bswap32)
    return asc_stl_lib_builtin_bswap32(__val);
#else
    return ::asc::std::__byteswap_generic(__val);
#endif
}

[[nodiscard]] CANN_ASC_STL_API constexpr uint64_t __byteswap_impl(uint64_t __val) noexcept
{
#if defined(asc_stl_lib_builtin_bswap32)
    // Host: two 32-bit builtin swaps plus a half-word swap (avoids version
    // differences in 64-bit builtin support)
    const uint32_t __lo = static_cast<uint32_t>(__val);
    const uint32_t __hi = static_cast<uint32_t>(__val >> 32);
    return (static_cast<uint64_t>(asc_stl_lib_builtin_bswap32(__lo)) << 32) |
        static_cast<uint64_t>(asc_stl_lib_builtin_bswap32(__hi));
#else
    // Device: portable shift loop (the aiv backend has no scalar bswap)
    return ::asc::std::__byteswap_generic(__val);
#endif
}

#if asc_stl_lib_detail_has_int128()
[[nodiscard]] CANN_ASC_STL_API constexpr __uint128_t __byteswap_impl(__uint128_t __val) noexcept
{
    // CCE has no bswap128 builtin: decompose into two already-verified 64-bit
    // swaps (the base numeric_limits has no int128 specialization; the swapped
    // high half lands in the low position and vice versa)
    constexpr int __shift = 64;
    return static_cast<__uint128_t>(::asc::std::__byteswap_impl(static_cast<uint64_t>(__val >> __shift))) |
        (static_cast<__uint128_t>(::asc::std::__byteswap_impl(static_cast<uint64_t>(__val))) << __shift);
}
#endif  // asc_stl_lib_detail_has_int128()

//! @brief Reverses the byte order of @p value (per-byte reversal of the object
//! representation); single-byte types are the identity, and bool and
//! non-integral types do not participate (bool is explicitly excluded).
template <class Integer, enable_if_t<__byteswap_allowed<remove_cv_t<Integer>>::value, int> = 0>
asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr Integer byteswap(Integer value) noexcept
{
    if constexpr (sizeof(Integer) == 1) {
        return value;
    } else if constexpr (sizeof(Integer) == 2) {
        return static_cast<Integer>(
            ::asc::std::__byteswap_impl(static_cast<uint16_t>(::asc::std::__to_unsigned_like(value))));
    } else if constexpr (sizeof(Integer) == 4) {
        return static_cast<Integer>(
            ::asc::std::__byteswap_impl(static_cast<uint32_t>(::asc::std::__to_unsigned_like(value))));
    } else if constexpr (sizeof(Integer) == 8) {
        return static_cast<Integer>(
            ::asc::std::__byteswap_impl(static_cast<uint64_t>(::asc::std::__to_unsigned_like(value))));
    } else {
        return static_cast<Integer>(
            ::asc::std::__byteswap_impl(static_cast<__uint128_t>(::asc::std::__to_unsigned_like(value))));
    }
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_bit_byteswap_h
