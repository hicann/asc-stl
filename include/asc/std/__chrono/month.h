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

#ifndef asc_stl_lib_guard_std_detail_chrono_month_h
#define asc_stl_lib_guard_std_detail_chrono_month_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__chrono/duration.h>

asc_stl_lib_begin_namespace

namespace chrono {
struct __month_constant_factory;
class month {
private:
    friend struct __month_constant_factory;

    constexpr month(unsigned __value, int) noexcept : __month_(__value)
    {}
    // Zero-initialized: a default-constructed month deterministically yields ok() == false, avoiding the
    // undefined behavior of reading an uninitialized unsigned value
    unsigned char __month_{};

    asc_stl_lib_api constexpr void __add_clamped(long long __add) noexcept
    {
        const auto __mu = static_cast<long long>(static_cast<unsigned>(__month_)) + (__add - 1);
        const auto __yr = (__mu >= 0 ? __mu : __mu - 11) / 12;
        __month_ = static_cast<unsigned char>(__mu - __yr * 12 + 1);
    }

public:
    asc_stl_lib_api constexpr month() = default;
    asc_stl_lib_api explicit constexpr month(unsigned __month) noexcept : __month_(static_cast<unsigned char>(__month))
    {}
    asc_stl_lib_api constexpr month& operator++() noexcept
    {
        __add_clamped(1);
        return *this;
    }
    asc_stl_lib_api constexpr month operator++(int) noexcept
    {
        month __tmp = *this;
        __add_clamped(1);
        return __tmp;
    }
    asc_stl_lib_api constexpr month& operator--() noexcept
    {
        __add_clamped(-1);
        return *this;
    }
    asc_stl_lib_api constexpr month operator--(int) noexcept
    {
        month __tmp = *this;
        __add_clamped(-1);
        return __tmp;
    }

    asc_stl_lib_api constexpr month& operator+=(const months& __dm) noexcept
    {
        __add_clamped(__dm.count());
        return *this;
    }

    asc_stl_lib_api constexpr month& operator-=(const months& __dm) noexcept
    {
        __add_clamped(-static_cast<long long>(__dm.count()));
        return *this;
    }

    asc_stl_lib_api explicit constexpr operator unsigned() const noexcept
    {
        return __month_;
    }

    asc_stl_lib_nodiscard asc_stl_lib_api constexpr bool ok() const noexcept
    {
        return __month_ >= 1 && __month_ <= 12;
    }

    // Arithmetics

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr month operator+(
        const month& __lhs, const months& __rhs) noexcept
    {
        month __ret{__lhs};
        __ret.__add_clamped(__rhs.count());
        return __ret;
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr month operator+(
        const months& __lhs, const month& __rhs) noexcept
    {
        month __ret{__rhs};
        __ret.__add_clamped(__lhs.count());
        return __ret;
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr month operator-(
        const month& __lhs, const months& __rhs) noexcept
    {
        month __ret{__lhs};
        __ret.__add_clamped(-static_cast<long long>(__rhs.count()));
        return __ret;
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr months operator-(
        const month& __lhs, const month& __rhs) noexcept
    {
        auto const __dm = static_cast<unsigned>(__lhs) - static_cast<unsigned>(__rhs);
        return months(__dm <= 11 ? __dm : __dm + 12);
    }

    // Comparisons
    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator==(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) == static_cast<unsigned>(__rhs);
    }

#if !asc_stl_lib_detail_has_cxx20()
    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator!=(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) != static_cast<unsigned>(__rhs);
    }
#endif  // !asc_stl_lib_detail_has_cxx20()

    // Traditional relational operators (spaceship not supported)

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator<(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) < static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator>(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) > static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator<=(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) <= static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard asc_stl_lib_api friend constexpr bool operator>=(
        const month& __lhs, const month& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) >= static_cast<unsigned>(__rhs);
    }
};

struct __month_constant_factory {
    static constexpr month make(unsigned __value) noexcept
    {
        return month(__value, 0);
    }
};

inline constexpr month January = __month_constant_factory::make(1);
inline constexpr month February = __month_constant_factory::make(2);
inline constexpr month March = __month_constant_factory::make(3);
inline constexpr month April = __month_constant_factory::make(4);
inline constexpr month May = __month_constant_factory::make(5);
inline constexpr month June = __month_constant_factory::make(6);
inline constexpr month July = __month_constant_factory::make(7);
inline constexpr month August = __month_constant_factory::make(8);
inline constexpr month September = __month_constant_factory::make(9);
inline constexpr month October = __month_constant_factory::make(10);
inline constexpr month November = __month_constant_factory::make(11);
inline constexpr month December = __month_constant_factory::make(12);
}  // namespace chrono

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_chrono_month_h
