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

#pragma once

#include <asc/std/chrono>
#include <asc/std/limits>
#include <asc/std/type_traits>

#include "support/floating_rep_semantics.h"

namespace asc_stl_test_chrono::member_boundaries {
namespace c = ::asc::std::chrono;
namespace s = ::asc::std;
using millis_point = c::sys_time<c::milliseconds>;
using small_ticks = c::duration<signed char>;
using narrow_point = c::sys_time<small_ticks>;

template <class Clock, class = void>
struct has_now : s::false_type {};
template <class Clock>
struct has_now<Clock, s::void_t<decltype(Clock::now())>> : s::true_type {};

template <class T>
CANN_ASC_STL_API bool destroy_calendar(const T& source, bool valid)
{
    static_assert(s::is_trivially_destructible_v<T> && s::is_nothrow_destructible_v<T>);
    union {
        T value;
    } slot{source};
    const bool matches = slot.value.ok() == valid;
    slot.value.~T();
    return matches;
}

constexpr unsigned case_count = 100;

CANN_ASC_STL_API CANN_ASC_STL_DETAIL_NO_INLINE bool check(unsigned which, int d)
{
    const unsigned u = static_cast<unsigned>(d);
    switch (which) {
        case 0: {  // make24
            return c::make24(c::hours{12 + d}, false).count() == 0 && c::make24(c::hours{12 + d}, true).count() == 12 &&
                c::make24(c::hours{1 + d}, true).count() == 13 && c::make24(c::hours{11 + d}, false).count() == 11;
        }
        case 1: {  // microseconds
            return c::duration_cast<c::nanoseconds>(c::microseconds{-1 + d}).count() == -1000 &&
                c::duration_cast<c::nanoseconds>(c::microseconds{d}).count() == 0;
        }
        case 2: {  // milliseconds
            return c::duration_cast<c::microseconds>(c::milliseconds{-1 + d}).count() == -1000 &&
                c::duration_cast<c::microseconds>(c::milliseconds{d}).count() == 0;
        }
        case 3: {  // minutes
            return c::duration_cast<c::seconds>(c::minutes{-1 + d}).count() == -60 &&
                c::duration_cast<c::seconds>(c::minutes{d}).count() == 0;
        }
        case 4: {  // month
            return !c::month{u}.ok() && c::month{u + 12} == c::December && !c::month{u + 13}.ok();
        }
        case 5: {  // month::month
            static_assert(!s::is_convertible_v<unsigned, c::month>);
            const c::month source{12 + u};
            const c::month copy{source};
            return !c::month{}.ok() && copy == c::December && !c::month{13 + u}.ok();
        }
        case 6: {  // month::ok
            return !c::month{u}.ok() && c::month{u + 1}.ok() && c::month{u + 12}.ok() && !c::month{u + 13}.ok();
        }
        case 7: {  // month::operator++
            c::month v{12 + u};
            return &(++v) == &v && v == c::January && (v++) == c::January && v == c::February;
        }
        case 8: {  // month::operator+=
            c::month v{u + 1};
            return &(v += c::months{-25}) == &v && v == c::December && (v += c::months{12}) == c::December;
        }
        case 9: {  // month::operator--
            c::month v{1 + u};
            return &(--v) == &v && v == c::December && v-- == c::December && v == c::November;
        }
        case 10: {  // month::operator-=
            c::month v{u + 12};
            return &(v -= c::months{-25}) == &v && v == c::January && (v -= c::months{12}) == c::January;
        }
        case 11: {  // month_day
            return (c::February / c::day{29 + u}).ok() && !(c::April / c::day{31 + u}).ok();
        }
        case 12: {  // month_day::day
            return (c::April / c::day{31 + u}).day() == c::day{31} && (c::January / c::day{u}).day() == c::day{0};
        }
        case 13: {  // month_day::month
            return (c::month{13 + u} / c::day{1}).month() == c::month{13} &&
                (c::December / c::day{31 + u}).month() == c::December;
        }
        case 14: {  // month_day::month_day
            const c::month_day source{c::February, c::day{29 + u}};
            const c::month_day copy{source};
            return !c::month_day{}.ok() && copy.month() == c::February && copy.day() == c::day{29} &&
                !c::month_day{c::February, c::day{30 + u}}.ok();
        }
        case 15: {  // month_day::ok
            return (c::April / c::day{30 + u}).ok() && !(c::April / c::day{31 + u}).ok() &&
                !(c::month{u} / c::day{1}).ok() && !(c::January / c::day{u}).ok();
        }
        case 16: {  // month_day::~month_day
            return destroy_calendar(c::month_day{c::February, c::day{29 + u}}, true) &&
                destroy_calendar(c::month_day{c::February, c::day{30 + u}}, false);
        }
        case 17: {  // month_day_last
            return (c::year{2000 + d} / c::February / c::last).day() == c::day{29} &&
                !(c::month{13 + u} / c::last).ok();
        }
        case 18: {  // month_day_last::month
            return c::month_day_last{c::month{u}}.month() == c::month{0} &&
                c::month_day_last{c::month{12 + u}}.month() == c::December;
        }
        case 19: {  // month_day_last::month_day_last
            static_assert(!s::is_convertible_v<c::month, c::month_day_last>);
            const c::month_day_last source{c::month{12 + u}};
            const c::month_day_last copy{source};
            return copy.month() == c::December && copy.ok() && !c::month_day_last{c::month{u}}.ok();
        }
        case 20: {  // month_day_last::ok
            return !(c::month{u} / c::last).ok() && (c::month{u + 1} / c::last).ok() &&
                (c::month{u + 12} / c::last).ok() && !(c::month{u + 13} / c::last).ok();
        }
        case 21: {  // month_day_last::~month_day_last
            return destroy_calendar(c::month_day_last{c::month{u + 12}}, true) &&
                destroy_calendar(c::month_day_last{c::month{u}}, false);
        }
        case 22: {  // month_weekday
            return (c::February / c::Monday[5 + u]).ok() && !(c::February / c::Monday[6 + u]).ok();
        }
        case 23: {  // month_weekday::month
            return (c::month{u} / c::Friday[1]).month() == c::month{0} &&
                (c::month{12 + u} / c::Friday[0]).month() == c::December;
        }
        case 24: {  // month_weekday::month_weekday
            const c::month_weekday source{c::month{12 + u}, c::Saturday[5]};
            const c::month_weekday copy{source};
            return !c::month_weekday{}.ok() && copy.month() == c::December &&
                copy.weekday_indexed() == c::Saturday[5] && !(c::December / c::Saturday[u]).ok();
        }
        case 25: {  // month_weekday::ok
            return (c::month{u + 1} / c::Sunday[5]).ok() && !(c::month{13 + u} / c::Sunday[1]).ok() &&
                !(c::January / c::weekday{8 + u}[1]).ok() && !(c::January / c::Sunday[6 + u]).ok();
        }
        case 26: {  // month_weekday::weekday_indexed
            return (c::April / c::Saturday[u]).weekday_indexed().index() == 0 &&
                (c::April / c::weekday{6 + u}[5]).weekday_indexed() == c::Saturday[5];
        }
        case 27: {  // month_weekday::~month_weekday
            return destroy_calendar(c::month_weekday{c::January, c::Friday[5 + u]}, true) &&
                destroy_calendar(c::month_weekday{c::January, c::Friday[u]}, false);
        }
        case 28: {  // month_weekday_last
            return (c::December / c::weekday{6 + u}[c::last]).ok() && !(c::December / c::weekday{8 + u}[c::last]).ok();
        }
        case 29: {  // month_weekday_last::month
            return (c::month{13 + u} / c::Sunday[c::last]).month() == c::month{13} &&
                (c::month{12 + u} / c::Sunday[c::last]).month() == c::December;
        }
        case 30: {  // month_weekday_last::month_weekday_last
            const c::month_weekday_last source{c::month{12 + u}, c::Sunday[c::last]};
            const c::month_weekday_last copy{source};
            return copy.month() == c::December && copy.weekday_last().weekday() == c::Sunday &&
                !(c::month{u} / c::Sunday[c::last]).ok();
        }
        case 31: {  // month_weekday_last::ok
            return (c::January / c::weekday{7 + u}[c::last]).ok() && !(c::month{13 + u} / c::Sunday[c::last]).ok() &&
                !(c::January / c::weekday{8 + u}[c::last]).ok();
        }
        case 32: {  // month_weekday_last::weekday_last
            return (c::February / c::weekday{7 + u}[c::last]).weekday_last().weekday() == c::Sunday &&
                !(c::February / c::weekday{8 + u}[c::last]).weekday_last().ok();
        }
        case 33: {  // month_weekday_last::~month_weekday_last
            return destroy_calendar(c::month_weekday_last{c::December, c::weekday{u + 6}[c::last]}, true) &&
                destroy_calendar(c::month_weekday_last{c::December, c::weekday{u + 8}[c::last]}, false);
        }
        case 34: {  // months
            return c::duration_cast<c::seconds>(c::months{-1 + d}).count() == -2629746 &&
                c::duration_cast<c::seconds>(c::months{d}).count() == 0;
        }
        case 35: {  // nanoseconds
            return c::duration_cast<c::microseconds>(c::nanoseconds{-999 + d}).count() == 0 &&
                c::duration_cast<c::microseconds>(c::nanoseconds{-1000 + d}).count() == -1;
        }
        case 36: {  // round
            return c::round<c::seconds>(c::milliseconds{-2500 + d}).count() == -2 &&
                c::round<c::seconds>(c::milliseconds{-3500 + d}).count() == -4 &&
                c::round<c::seconds>(millis_point{c::milliseconds{1500 + d}}).time_since_epoch().count() == 2 &&
                c::round<c::seconds>(millis_point{c::milliseconds{2500 + d}}).time_since_epoch().count() == 2;
        }
        case 37: {  // seconds
            return c::duration_cast<c::milliseconds>(c::seconds{-1 + d}).count() == -1000 &&
                c::duration_cast<c::milliseconds>(c::seconds{d}).count() == 0;
        }
        case 38: {  // sys_days
            static_assert(!s::is_convertible_v<c::local_days, c::sys_days>);
            return c::year_month_day{c::sys_days{c::days{-1 + d}}} == c::year{1969} / c::December / 31 &&
                c::sys_days{c::days{d}}.time_since_epoch().count() == 0;
        }
        case 39: {  // sys_seconds
            static_assert(s::is_same_v<c::sys_seconds::clock, c::system_clock> &&
                !s::is_same_v<c::sys_seconds::clock, c::local_t>);
            return c::sys_seconds{c::seconds{-1 + d}}.time_since_epoch().count() == -1 &&
                (c::sys_seconds{c::seconds{-1 + d}} + c::seconds{1}).time_since_epoch().count() == 0;
        }
        case 40: {  // sys_time
            static_assert(!s::is_constructible_v<millis_point, c::local_time<c::milliseconds>>);
            return millis_point{c::milliseconds{-1 + d}}.time_since_epoch().count() == -1 &&
                millis_point{}.time_since_epoch().count() == 0;
        }
        case 41: {  // system_clock
            static_assert(!has_now<c::system_clock>::value);
            return c::system_clock::time_point{}.time_since_epoch().count() == 0 &&
                c::system_clock::time_point{c::nanoseconds{d - 1}}.time_since_epoch().count() == -1;
        }
        case 42: {  // system_clock::duration
            static_assert(s::is_same_v<c::system_clock::duration, c::nanoseconds>);
            return c::duration_cast<c::system_clock::duration>(c::seconds{d - 1}).count() == -1000000000 &&
                c::system_clock::duration::zero().count() == 0;
        }
        case 43: {  // system_clock::is_steady
            static_assert(s::is_same_v<decltype(c::system_clock::is_steady), const bool>);
            const c::sys_seconds p{c::seconds{d - 1}};
            return !c::system_clock::is_steady && (p - c::sys_seconds{}).count() == -1;
        }
        case 44: {  // system_clock::period
            return c::system_clock::period::num == 1 && c::system_clock::period::den == 1000000000 &&
                c::system_clock::period::den != c::milliseconds::period::den;
        }
        case 45: {  // system_clock::rep
            static_assert(s::is_same_v<c::system_clock::rep, c::nanoseconds::rep>);
            const c::system_clock::rep v = d - 1;
            return c::system_clock::duration{v}.count() == -1 && s::numeric_limits<c::system_clock::rep>::lowest() < 0;
        }
        case 46: {  // time_point
            static_assert(!s::is_constructible_v<millis_point, c::local_time<c::milliseconds>>);
            return millis_point{}.time_since_epoch().count() == 0 &&
                millis_point{c::milliseconds{d - 1}} < millis_point{};
        }
        case 47: {  // time_point::clock
            static_assert(
                s::is_same_v<millis_point::clock, c::system_clock> && !s::is_same_v<millis_point::clock, c::local_t>);
            return c::sys_time<c::seconds>{c::seconds{d - 1}}.time_since_epoch().count() == -1;
        }
        case 48: {  // time_point::duration
            static_assert(s::is_same_v<millis_point::duration, c::milliseconds> &&
                !s::is_same_v<millis_point::duration, c::seconds>);
            return millis_point{millis_point::duration{-1 + d}}.time_since_epoch().count() == -1 &&
                millis_point::duration::zero().count() == 0;
        }
        case 49: {  // time_point::max
            return narrow_point::max().time_since_epoch().count() == 127 &&
                narrow_point{small_ticks{static_cast<signed char>(126 + d)}} < narrow_point::max();
        }
        case 50: {  // time_point::min
            return narrow_point::min().time_since_epoch().count() == -128 &&
                narrow_point{small_ticks{static_cast<signed char>(-127 + d)}} > narrow_point::min();
        }
        case 51: {  // time_point::operator++
            millis_point p{c::milliseconds{-1 + d}};
            return &(++p) == &p && p.time_since_epoch().count() == 0 && (p++).time_since_epoch().count() == 0 &&
                p.time_since_epoch().count() == 1;
        }
        case 52: {  // time_point::operator+=
            millis_point p{c::milliseconds{-1000 + d}};
            return &(p += c::seconds{1}) == &p && p.time_since_epoch().count() == 0 &&
                (p += c::milliseconds{-1}).time_since_epoch().count() == -1;
        }
        case 53: {  // time_point::operator--
            millis_point p{c::milliseconds{1 + d}};
            return &(--p) == &p && p.time_since_epoch().count() == 0 && (p--).time_since_epoch().count() == 0 &&
                p.time_since_epoch().count() == -1;
        }
        case 54: {  // time_point::operator-=
            millis_point p{c::milliseconds{-1000 + d}};
            return &(p -= c::seconds{-1}) == &p && p.time_since_epoch().count() == 0 &&
                (p -= c::milliseconds{1}).time_since_epoch().count() == -1;
        }
        case 55: {  // time_point::period
            return millis_point::period::num == 1 && millis_point::period::den == 1000 &&
                c::time_point_cast<c::milliseconds>(c::sys_seconds{c::seconds{d - 1}}).time_since_epoch().count() ==
                -1000;
        }
        case 56: {  // time_point::rep
            static_assert(
                s::is_same_v<narrow_point::rep, signed char> && !s::is_same_v<narrow_point::rep, unsigned char>);
            return narrow_point{small_ticks{static_cast<signed char>(d - 1)}}.time_since_epoch().count() == -1;
        }
        case 57: {  // time_point::time_point
            static_assert(!s::is_constructible_v<c::sys_seconds, millis_point>);
            const millis_point source{c::milliseconds{-1 + d}};
            const millis_point copy{source};
            const millis_point from_seconds{c::sys_seconds{c::seconds{-1 + d}}};
            return millis_point{}.time_since_epoch().count() == 0 && copy.time_since_epoch().count() == -1 &&
                from_seconds.time_since_epoch().count() == -1000;
        }
        case 58: {  // time_point::time_since_epoch
            return millis_point{c::milliseconds{-1 + d}}.time_since_epoch() == c::milliseconds{-1} &&
                millis_point{}.time_since_epoch() == c::milliseconds{0};
        }
        case 59: {  // time_point_cast
            return c::time_point_cast<c::seconds>(millis_point{c::milliseconds{-999 + d}}).time_since_epoch().count() ==
                0 &&
                c::time_point_cast<c::seconds>(millis_point{c::milliseconds{-1001 + d}}).time_since_epoch().count() ==
                -1;
        }
        case 60: {  // treat_as_floating_point
            return c::treat_as_floating_point<float>::value && !c::treat_as_floating_point<int>::value &&
                c::treat_as_floating_point<asc_stl_chrono_trait_test::customized_rep>::value &&
                !c::treat_as_floating_point<asc_stl_chrono_trait_test::ordinary_rep>::value;
        }
        case 61: {  // treat_as_floating_point_v
            return c::treat_as_floating_point_v<float> && !c::treat_as_floating_point_v<int> &&
                c::treat_as_floating_point_v<asc_stl_chrono_trait_test::customized_rep> &&
                !c::treat_as_floating_point_v<asc_stl_chrono_trait_test::ordinary_rep>;
        }
        case 62: {  // weekday
            return c::weekday{u} == c::Sunday && c::weekday{7 + u} == c::Sunday && !c::weekday{8 + u}.ok();
        }
        case 63: {  // weekday::c_encoding
            return c::weekday{u}.c_encoding() == 0 && c::weekday{6 + u}.c_encoding() == 6 &&
                c::weekday{7 + u}.c_encoding() == 0;
        }
        case 64: {  // weekday::iso_encoding
            return c::weekday{u}.iso_encoding() == 7 && c::weekday{7 + u}.iso_encoding() == 7 &&
                c::weekday{1 + u}.iso_encoding() == 1;
        }
        case 65: {  // weekday::ok
            return c::weekday{u}.ok() && c::weekday{6 + u}.ok() && c::weekday{7 + u}.ok() && !c::weekday{8 + u}.ok();
        }
        case 66: {  // weekday::operator++
            c::weekday v{6 + u};
            return &(++v) == &v && v == c::Sunday && (v++) == c::Sunday && v == c::Monday;
        }
        case 67: {  // weekday::operator+=
            c::weekday v{u};
            return &(v += c::days{-8}) == &v && v == c::Saturday && (v += c::days{14}) == c::Saturday;
        }
        case 68: {  // weekday::operator--
            c::weekday v{u};
            return &(--v) == &v && v == c::Saturday && v-- == c::Saturday && v == c::Friday;
        }
        case 69: {  // weekday::operator-=
            c::weekday v{6 + u};
            return &(v -= c::days{-8}) == &v && v == c::Sunday && (v -= c::days{14}) == c::Sunday;
        }
        case 70: {  // weekday::operator=
            const c::weekday source{8 + u};
            c::weekday v{1 + u};
            const c::weekday& same = v;
            return &(v = source) == &v && !v.ok() && (v = c::weekday{7 + u}) == c::Sunday && (v = same) == c::Sunday;
        }
        case 71: {  // weekday::operator[]
            return !c::Monday[u].ok() && c::Monday[5 + u].ok() && !c::Monday[6 + u].ok() &&
                c::weekday{7 + u}[c::last].weekday() == c::Sunday && !c::weekday{8 + u}[c::last].ok();
        }
        case 72: {  // weekday::weekday
            static_assert(
                s::is_convertible_v<c::sys_days, c::weekday> && !s::is_convertible_v<c::local_days, c::weekday>);
            const c::weekday source{7 + u};
            const c::weekday copy{source};
            return copy == c::Sunday && !c::weekday{8 + u}.ok() &&
                c::weekday{c::sys_days{c::days{-1 + d}}} == c::Wednesday &&
                c::weekday{c::local_days{c::days{d}}} == c::Thursday;
        }
        case 73: {  // weekday::~weekday
            return destroy_calendar(c::weekday{7 + u}, true) && destroy_calendar(c::weekday{8 + u}, false);
        }
        case 74: {  // weekday_indexed
            return c::weekday_indexed{c::Sunday, 5 + u}.ok() && !c::weekday_indexed{c::Sunday, u}.ok() &&
                !c::weekday_indexed{c::weekday{8 + u}, 1}.ok();
        }
        case 75: {  // weekday_indexed::index
            return c::Sunday[u].index() == 0 && c::Sunday[5 + u].index() == 5 && c::Sunday[6 + u].index() == 6;
        }
        case 76: {  // weekday_indexed::ok
            return !c::Monday[u].ok() && c::Monday[1 + u].ok() && c::Monday[5 + u].ok() && !c::Monday[6 + u].ok() &&
                !c::weekday{8 + u}[1].ok();
        }
        case 77: {  // weekday_indexed::weekday
            return c::weekday{7 + u}[0].weekday() == c::Sunday && !c::weekday{8 + u}[1].weekday().ok();
        }
        case 78: {  // weekday_indexed::weekday_indexed
            const c::weekday_indexed source{c::weekday{7 + u}, 5};
            const c::weekday_indexed copy{source};
            return !c::weekday_indexed{}.ok() && copy.weekday() == c::Sunday && copy.index() == 5 &&
                !c::weekday_indexed{c::Sunday, 6 + u}.ok();
        }
        case 79: {  // weekday_indexed::~weekday_indexed
            return destroy_calendar(c::weekday_indexed{c::Monday, 1 + u}, true) &&
                destroy_calendar(c::weekday_indexed{c::Monday, u}, false);
        }
        case 80: {  // weekday_last
            return c::weekday_last{c::weekday{7 + u}}.weekday() == c::Sunday &&
                !c::weekday_last{c::weekday{8 + u}}.ok();
        }
        case 81: {  // weekday_last::ok
            return c::weekday{u}[c::last].ok() && c::weekday{7 + u}[c::last].ok() && !c::weekday{8 + u}[c::last].ok();
        }
        case 82: {  // weekday_last::weekday
            return c::weekday_last{c::weekday{6 + u}}.weekday() == c::Saturday &&
                !c::weekday_last{c::weekday{8 + u}}.weekday().ok();
        }
        case 83: {  // weekday_last::weekday_last
            static_assert(!s::is_convertible_v<c::weekday, c::weekday_last>);
            const c::weekday_last source{c::weekday{7 + u}};
            const c::weekday_last copy{source};
            return copy.weekday() == c::Sunday && copy.ok() && !c::weekday_last{c::weekday{8 + u}}.ok();
        }
        case 84: {  // weekday_last::~weekday_last
            return destroy_calendar(c::weekday_last{c::weekday{7 + u}}, true) &&
                destroy_calendar(c::weekday_last{c::weekday{8 + u}}, false);
        }
        case 85: {  // weeks
            return c::duration_cast<c::days>(c::weeks{-1 + d}).count() == -7 &&
                c::duration_cast<c::days>(c::weeks{d}).count() == 0;
        }
        case 86: {  // year
            return c::year{-32767 + d}.ok() && c::year{32767 + d}.ok() && !c::year{-32768 + d}.ok() && c::year{d}.ok();
        }
        case 87: {  // year::is_leap
            return !c::year{1900 + d}.is_leap() && c::year{2000 + d}.is_leap() && c::year{2024 + d}.is_leap() &&
                !c::year{2023 + d}.is_leap();
        }
        case 88: {  // year::max
            return static_cast<int>(c::year::max()) == 32767 && c::year::max().ok() &&
                c::year{32766 + d} < c::year::max();
        }
        case 89: {  // year::min
            return static_cast<int>(c::year::min()) == -32767 && c::year::min().ok() && !c::year{-32768 + d}.ok();
        }
        case 90: {  // year::ok
            return !c::year{-32768 + d}.ok() && c::year{-32767 + d}.ok() && c::year{d}.ok() && c::year{32767 + d}.ok();
        }
        case 91: {  // year::operator+
            const c::year y{-1 + d};
            return +y == c::year{-1} && y + c::years{1} == c::year{0} && c::years{1} + y == c::year{0};
        }
        case 92: {  // year::operator++
            c::year v{-1 + d};
            return &(++v) == &v && v == c::year{0} && v++ == c::year{0} && v == c::year{1};
        }
        case 93: {  // year::operator+=
            c::year v{-32766 + d};
            return &(v += c::years{-1}) == &v && v == c::year{-32767} && (v += c::years{1}) == c::year{-32766};
        }
        case 94: {  // year::operator-
            const c::year y{-1 + d};
            return -y == c::year{1} && y - c::years{-1} == c::year{0} && (y - c::year{1}).count() == -2;
        }
        case 95: {  // year::operator--
            c::year v{1 + d};
            return &(--v) == &v && v == c::year{0} && v-- == c::year{0} && v == c::year{-1};
        }
        case 96: {  // year::operator-=
            c::year v{32766 + d};
            return &(v -= c::years{-1}) == &v && v == c::year{32767} && (v -= c::years{1}) == c::year{32766};
        }
        case 97: {  // year::year
            static_assert(!s::is_convertible_v<int, c::year>);
            const c::year source{-32767 + d};
            const c::year copy{source};
            return static_cast<int>(c::year{}) == 0 && static_cast<int>(copy) == -32767 && !c::year{-32768 + d}.ok();
        }
        case 98: {  // year::~year
            return destroy_calendar(c::year{-32767 + d}, true) && destroy_calendar(c::year{-32768 + d}, false);
        }
        case 99: {  // year_month
            const c::year_month ym{c::year{1999 + d}, c::December};
            return ym.ok() && ym + c::months{1} == (c::year{2000} / c::January) &&
                !(c::year{2000 + d} / c::month{u}).ok() && !(c::year{-32768 + d} / c::January).ok();
        }
        default:
            return false;
    }
}
}  // namespace asc_stl_test_chrono::member_boundaries
