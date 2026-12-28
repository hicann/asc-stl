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

#ifndef asc_stl_lib_guard_test_cases_asc_std_chrono_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_chrono_device_checks_h

#include <asc/std/chrono>

#include "calendar_boundaries.h"
#include "calendar_member_boundaries.h"
#include "calendar_composite_boundaries.h"

namespace asc_stl_test_chrono {
namespace calendar_check = asc::std::chrono;
static_assert(calendar_check::weekday(calendar_check::sys_days(calendar_check::days::max())).c_encoding() == 5);
static_assert((calendar_check::weekday(0) - calendar_check::days::min()).c_encoding() == 2);
static_assert(unsigned(calendar_check::month(1) - calendar_check::months::min()) == 9);
namespace literals = asc::std::literals::chrono_literals;
inline constexpr bool literal_h_bounds =
    literals::operator"" h(0ULL).count() == 0 && literals::operator"" h(1.5L).count() == 1.5L;
inline constexpr bool literal_min_bounds = literals::operator"" min(0ULL).count() == 0 &&
    literals::operator"" min(1.5L).count() == 1.5L;  // NOLINT(build/include_what_you_use)
inline constexpr bool literal_ms_bounds =
    literals::operator"" ms(0ULL).count() == 0 && literals::operator"" ms(1.5L).count() == 1.5L;
inline constexpr bool literal_ns_bounds =
    literals::operator"" ns(0ULL).count() == 0 && literals::operator"" ns(1.5L).count() == 1.5L;
inline constexpr bool literal_s_bounds =
    literals::operator"" s(0ULL).count() == 0 && literals::operator"" s(1.5L).count() == 1.5L;
inline constexpr bool literal_us_bounds =
    literals::operator"" us(0ULL).count() == 0 && literals::operator"" us(1.5L).count() == 1.5L;

template <class NegativeType, class EqualType, class ZeroType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_duration_order(
    NegativeType& negative, EqualType& equal, ZeroType& zero)
{
    if (!(negative == equal) || negative == zero || negative != equal || !(negative != zero))
        return 36;
    if (!(negative < zero) || zero < negative || !(negative <= equal) || zero <= negative)
        return 37;
    if (!(zero > negative) || equal > negative || !(negative >= equal) || negative >= zero)
        return 38;
    return 0;
}

template <class NegativeType, class EqualType, class ZeroType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_duration_arithmetic(
    NegativeType& negative, EqualType& equal, ZeroType& zero, int seed)
{
    namespace c = ::asc::std::chrono;
    if ((negative % 3).count() != -1 || (negative % c::milliseconds{3}).count() != -1)
        return 39;
    if ((negative * 0).count() != 0 || (-2 * negative).count() != 14)
        return 40;
    if ((negative + c::microseconds{7000}).count() != 0 || (c::December + c::months{1}) != c::January)
        return 41;
    if ((negative - equal).count() != 0 || (c::January - c::months{1}) != c::December)
        return 42;
    if ((negative / 2).count() != -3 || (negative / c::milliseconds{-2}) != 3 || !(c::February / c::last).ok())
        return 43;
    using parts = c::hh_mm_ss<c::milliseconds>;
    if (static_cast<parts::precision>(parts{negative}).count() != -seed ||
        static_cast<parts::precision>(parts{zero}).count() != 0)
        return 44;
    return 0;
}

template <class DecemberType, class FebruaryType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_month_end_conversions(
    DecemberType& december, FebruaryType& february)
{
    namespace c = ::asc::std::chrono;
    const auto ymd = december / 31;
    const auto leap_ymd = february / 29;
    if (static_cast<c::local_days>(ymd).time_since_epoch().count() != -1 ||
        static_cast<c::local_days>(leap_ymd).time_since_epoch().count() != 11016)
        return 45;
    if (static_cast<c::sys_days>(ymd).time_since_epoch().count() != -1 ||
        static_cast<c::sys_days>(leap_ymd).time_since_epoch().count() != 11016)
        return 46;
    const auto month_end = december / c::last;
    const auto leap_month_end = february / c::last;
    if (static_cast<c::local_days>(month_end).time_since_epoch().count() != -1 ||
        static_cast<c::local_days>(leap_month_end).time_since_epoch().count() != 11016)
        return 47;
    if (static_cast<c::sys_days>(month_end).time_since_epoch().count() != -1 ||
        static_cast<c::sys_days>(leap_month_end).time_since_epoch().count() != 11016)
        return 48;
    return 0;
}

template <class DecemberType, class FebruaryType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_weekday_conversions(
    DecemberType& december, FebruaryType& february)
{
    namespace c = ::asc::std::chrono;
    const auto indexed_day = december / c::Wednesday[5];
    const auto leap_indexed_day = february / c::Tuesday[5];
    if (static_cast<c::local_days>(indexed_day).time_since_epoch().count() != -1 ||
        static_cast<c::local_days>(leap_indexed_day).time_since_epoch().count() != 11016)
        return 49;
    if (static_cast<c::sys_days>(indexed_day).time_since_epoch().count() != -1 ||
        static_cast<c::sys_days>(leap_indexed_day).time_since_epoch().count() != 11016)
        return 50;
    const auto last_weekday = december / c::Wednesday[c::last];
    const auto leap_last_weekday = february / c::Tuesday[c::last];
    if (static_cast<c::local_days>(last_weekday).time_since_epoch().count() != -1 ||
        static_cast<c::local_days>(leap_last_weekday).time_since_epoch().count() != 11016)
        return 51;
    if (static_cast<c::sys_days>(last_weekday).time_since_epoch().count() != -1 ||
        static_cast<c::sys_days>(leap_last_weekday).time_since_epoch().count() != 11016)
        return 52;
    return 0;
}

asc_stl_lib_api int check_time_point_rounding(int seed)
{
    namespace c = ::asc::std::chrono;
    using tick = c::system_clock::duration;
    using point = c::system_clock::time_point;
    static_assert(asc::std::is_same_v<point::clock, c::system_clock> && asc::std::is_same_v<point::duration, tick>);
    const point epoch{};
    if (epoch.time_since_epoch() != tick::zero() || point{tick{-1}} >= epoch || point{tick{1}} <= epoch)
        return 35;
    const c::milliseconds tie{-500 * seed};
    if (c::floor<c::seconds>(tie).count() != -4 || c::ceil<c::seconds>(tie).count() != -3 ||
        c::round<c::seconds>(tie).count() != -4 || c::round<c::seconds>(tie + c::seconds(1)).count() != -2 ||
        c::duration_cast<c::seconds>(tie).count() != -3 || c::abs(tie).count() != 3500)
        return 1;
    c::time_point<c::system_clock, c::milliseconds> t(tie);
    if (c::time_point_cast<c::seconds>(t).time_since_epoch().count() != -3 ||
        c::floor<c::seconds>(t).time_since_epoch().count() != -4 ||
        c::ceil<c::seconds>(t).time_since_epoch().count() != -3 ||
        c::round<c::seconds>(t).time_since_epoch().count() != -4 || (c::seconds(3) + t - t).count() != 3000)
        return 2;
    t += c::seconds(5);
    if ((t++).time_since_epoch().count() != 1500 || (--t).time_since_epoch().count() != 1500)
        return 3;
    return 0;
}

asc_stl_lib_api int check_clock_components(int seed)
{
    namespace c = ::asc::std::chrono;
    const c::hh_mm_ss<c::milliseconds> hms(c::milliseconds(-3723000 - seed));
    if (!hms.is_negative() || hms.hours().count() != 1 || hms.minutes().count() != 2 || hms.seconds().count() != 3 ||
        hms.subseconds().count() != seed || hms.to_duration().count() != -3723007 || hms.fractional_width != 3)
        return 4;
    for (int i = 0; i < 24; ++i) {
        c::hours hour(i);
        if (c::is_am(hour) != (i < 12) || c::is_pm(hour) != (i >= 12) ||
            c::make12(hour).count() != ((i % 12) ? i % 12 : 12) || c::make24(c::make12(hour), i >= 12) != hour)
            return 5;
    }
    return 0;
}

template <class YType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_leap_calendar(YType& y)
{
    namespace c = ::asc::std::chrono;
    const c::year_month_day leap = y / c::February / 29;
    if (!leap.ok() || !y.is_leap() || (c::year(1900) / c::February / 29).ok() ||
        c::sys_days(leap).time_since_epoch().count() != 11016 || c::weekday(c::sys_days(leap)) != c::Tuesday ||
        c::year_month_day(c::local_days(leap)) != leap)
        return 6;
    const auto last_fri = y / c::February / c::Friday[c::last];
    const auto second_sun = y / c::February / c::Sunday[2];
    if (!second_sun.ok() || !last_fri.ok() || c::year_month_day(c::sys_days(second_sun)).day() != c::day(13) ||
        c::year_month_day(c::sys_days(last_fri)).day() != c::day(25))
        return 7;
    if ((c::December + c::months(1)) != c::January || (c::Sunday - c::days(1)) != c::Saturday ||
        (c::January - c::December) != c::months(1) || (c::Sunday - c::Saturday) != c::days(1))
        return 8;
    if (!c::February.ok() || c::month(0).ok() || c::month(13).ok() || !y.ok() || c::year(-32768).ok())
        return 9;
    return 0;
}

template <class YType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_invalid_dates(YType& y)
{
    namespace c = ::asc::std::chrono;
    c::year nonleap = y;
    nonleap -= c::years(100);
    const c::year_month_day_last leap_end(y, c::February / c::last);
    const c::year_month_day_last nonleap_end(nonleap, c::February / c::last);
    if (nonleap != c::year(1900) || !leap_end.ok() || leap_end.year() != y || leap_end.month() != c::February ||
        leap_end.day() != c::day(29) || nonleap_end.day() != c::day(28))
        return 10;
    if (c::year_month_day_last(y, c::month(13) / c::last).ok())
        return 11;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    namespace c = ::asc::std::chrono;
    static_assert(literal_h_bounds);
    static_assert(literal_min_bounds);
    static_assert(literal_ms_bounds);
    static_assert(literal_ns_bounds);
    static_assert(literal_s_bounds);
    static_assert(literal_us_bounds);
    const c::milliseconds negative{-seed};
    const c::microseconds equal{-1000 * seed};
    const c::seconds zero{};
    if (const int failure = check_duration_order(negative, equal, zero))
        return failure;
    if (const int failure = check_duration_arithmetic(negative, equal, zero, seed))
        return failure;
    const auto december = c::year{1969} / c::December;
    const auto february = c::year{2000} / c::February;
    if (const int failure = check_month_end_conversions(december, february))
        return failure;
    if (const int failure = check_weekday_conversions(december, february))
        return failure;
    if (const int failure = check_time_point_rounding(seed))
        return failure;
    if (const int failure = check_clock_components(seed))
        return failure;
    const c::year y(1993 + seed);
    if (const int failure = check_leap_calendar(y))
        return failure;
    if (const int failure = check_invalid_dates(y))
        return failure;
    for (unsigned i = 0; i < boundaries::case_count; ++i)
        if (!boundaries::check(i, seed - 7))
            return 100 + static_cast<int>(i);
    for (unsigned i = 0; i < member_boundaries::case_count; ++i)
        if (!member_boundaries::check(i, seed - 7))
            return 200 + static_cast<int>(i);
    if (const int failure = composite_boundaries::check(seed - 7))
        return 300 + failure;
    return 0;
}
}  // namespace asc_stl_test_chrono

#endif  // asc_stl_lib_guard_test_cases_asc_std_chrono_device_checks_h
