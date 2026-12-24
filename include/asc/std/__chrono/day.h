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

#ifndef asc_stl_lib_guard_std_detail_chrono_day_h
#define asc_stl_lib_guard_std_detail_chrono_day_h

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

// asc/__detail/visibility.h provides no such macro, so define it here,
// keeping only the inline semantics for hiding from the ABI.
#ifndef asc_stl_lib_detail_hide_from_abi
#define asc_stl_lib_detail_hide_from_abi inline
#endif

// asc/__config provides no standard-version number macro, so derive it from
// asc_stl_lib_detail_cplusplus instead.
#ifndef asc_stl_lib_detail_std_ver
#if asc_stl_lib_detail_cplusplus <= 199711L
#define asc_stl_lib_detail_std_ver 2003
#elif asc_stl_lib_detail_cplusplus <= 201103L
#define asc_stl_lib_detail_std_ver 2011
#elif asc_stl_lib_detail_cplusplus <= 201402L
#define asc_stl_lib_detail_std_ver 2014
#elif asc_stl_lib_detail_cplusplus <= 201703L
#define asc_stl_lib_detail_std_ver 2017
#elif asc_stl_lib_detail_cplusplus <= 202002L
#define asc_stl_lib_detail_std_ver 2020
#elif asc_stl_lib_detail_cplusplus <= 202302L
#define asc_stl_lib_detail_std_ver 2023
#else
#define asc_stl_lib_detail_std_ver 2024
#endif
#endif  // asc_stl_lib_detail_std_ver

CANN_ASC_STL_BEGIN_NAMESPACE

namespace chrono {
class day {
private:
    unsigned char __day_;

public:
    asc_stl_lib_detail_hide_from_abi day() = default;
    CANN_ASC_STL_API explicit constexpr day(unsigned __day) noexcept : __day_(static_cast<unsigned char>(__day))
    {}

    CANN_ASC_STL_API constexpr day& operator++() noexcept
    {
        ++__day_;
        return *this;
    }
    CANN_ASC_STL_API constexpr day operator++(int) noexcept
    {
        day __tmp = *this;
        ++__day_;
        return __tmp;
    }
    CANN_ASC_STL_API constexpr day& operator--() noexcept
    {
        --__day_;
        return *this;
    }
    CANN_ASC_STL_API constexpr day operator--(int) noexcept
    {
        day __tmp = *this;
        --__day_;
        return __tmp;
    }

    CANN_ASC_STL_API constexpr day& operator+=(const days& __dd) noexcept
    {
        __day_ += static_cast<unsigned char>(__dd.count());
        return *this;
    }

    CANN_ASC_STL_API constexpr day& operator-=(const days& __dd) noexcept
    {
        __day_ -= static_cast<unsigned char>(__dd.count());
        return *this;
    }

    CANN_ASC_STL_API explicit constexpr operator unsigned() const noexcept
    {
        return __day_;
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API constexpr bool ok() const noexcept
    {
        return __day_ >= 1 && __day_ <= 31;
    }

    // Arithmetics

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr day operator+(const day& __lhs, const days& __rhs) noexcept
    {
        return day{static_cast<unsigned>(__lhs) + static_cast<unsigned>(__rhs.count())};
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr day operator+(const days& __lhs, const day& __rhs) noexcept
    {
        return day{static_cast<unsigned>(__lhs.count()) + static_cast<unsigned>(__rhs)};
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr day operator-(const day& __lhs, const days& __rhs) noexcept
    {
        return day{static_cast<unsigned>(__lhs) - static_cast<unsigned>(__rhs.count())};
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr days operator-(const day& __lhs, const day& __rhs) noexcept
    {
        return days{static_cast<int>(static_cast<unsigned>(__lhs)) - static_cast<int>(static_cast<unsigned>(__rhs))};
    }

    // Comparisons

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator==(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) == static_cast<unsigned>(__rhs);
    }

#if asc_stl_lib_detail_std_ver <= 2017
    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator!=(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) != static_cast<unsigned>(__rhs);
    }
#endif  // asc_stl_lib_detail_std_ver <= 2017

    // Traditional relational operators (spaceship not supported)

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator<(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) < static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator>(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) > static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator<=(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) <= static_cast<unsigned>(__rhs);
    }

    asc_stl_lib_nodiscard CANN_ASC_STL_API friend constexpr bool operator>=(const day& __lhs, const day& __rhs) noexcept
    {
        return static_cast<unsigned>(__lhs) >= static_cast<unsigned>(__rhs);
    }
};
}  // namespace chrono

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_chrono_day_h
