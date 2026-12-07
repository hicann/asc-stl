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

namespace asc_stl_test_chrono::boundaries {
namespace c = ::asc::std::chrono;
namespace s = ::asc::std;
using ticks = c::duration<int>;
using parts = c::hh_mm_ss<c::milliseconds>;
using local_ms = c::local_time<c::milliseconds>;

template <class T, class = void>
struct can_abs : s::false_type {};

template <class T>
struct can_abs<T, s::void_t<decltype(c::abs(T{}))>> : s::true_type {};

CANN_ASC_STL_API bool month_end(c::month month, unsigned number, unsigned last, int delta)
{
    const c::year y{1900 + delta};
    return static_cast<unsigned>(month) == number && (y / month / c::day{last}).ok() &&
        !(y / month / c::day{last + 1}).ok() && (y / month / c::last).day() == c::day{last};
}

constexpr unsigned case_count = 67;

CANN_ASC_STL_API CANN_ASC_STL_DETAIL_NO_INLINE bool check(unsigned which, int delta)
{
    const unsigned u = static_cast<unsigned>(delta);
    switch (which) {
        case 0: {  // January
            return month_end(c::January, 1, 31, delta);
        }
        case 1: {  // February
            return month_end(c::February, 2, 28, delta);
        }
        case 2: {  // March
            return month_end(c::March, 3, 31, delta);
        }
        case 3: {  // April
            return month_end(c::April, 4, 30, delta);
        }
        case 4: {  // May
            return month_end(c::May, 5, 31, delta);
        }
        case 5: {  // June
            return month_end(c::June, 6, 30, delta);
        }
        case 6: {  // July
            return month_end(c::July, 7, 31, delta);
        }
        case 7: {  // August
            return month_end(c::August, 8, 31, delta);
        }
        case 8: {  // September
            return month_end(c::September, 9, 30, delta);
        }
        case 9: {  // October
            return month_end(c::October, 10, 31, delta);
        }
        case 10: {  // November
            return month_end(c::November, 11, 30, delta);
        }
        case 11: {  // December
            return month_end(c::December, 12, 31, delta);
        }
        case 12: {  // abs
            static_assert(!can_abs<c::duration<unsigned>>::value);
            return c::abs(ticks{-1 + delta}).count() == 1 && c::abs(ticks{delta}).count() == 0;
        }
        case 13: {  // ceil
            return c::ceil<c::seconds>(c::milliseconds{-1001 + delta}).count() == -1 &&
                c::ceil<c::seconds>(c::milliseconds{1000 + delta}).count() == 1 &&
                c::ceil<c::seconds>(local_ms{c::milliseconds{-999 + delta}}).time_since_epoch().count() == 0;
        }
        case 14: {  // day
            return !c::day{u}.ok() && c::day{u + 31}.ok() && !c::day{u + 32}.ok();
        }
        case 15: {  // day::day
            const c::day source{u + 31};
            const c::day copy{source};
            static_assert(!s::is_convertible_v<unsigned, c::day>);
            return !c::day{}.ok() && static_cast<unsigned>(copy) == 31 && !c::day{u + 32}.ok();
        }
        case 16: {  // day::ok
            return !c::day{u}.ok() && c::day{u + 1}.ok() && c::day{u + 31}.ok() && !c::day{u + 32}.ok();
        }
        case 17: {  // day::operator++
            c::day d{30 + u};
            return &(++d) == &d && d == c::day{31} && d++ == c::day{31} && !d.ok();
        }
        case 18: {  // day::operator+=
            c::day d{1 + u};
            return &(d += c::days{-1}) == &d && !d.ok() && (d += c::days{31}) == c::day{31};
        }
        case 19: {  // day::operator--
            c::day d{2 + u};
            return &(--d) == &d && d == c::day{1} && d-- == c::day{1} && !d.ok();
        }
        case 20: {  // day::operator-=
            c::day d{31 + u};
            return &(d -= c::days{-1}) == &d && !d.ok() && (d -= c::days{31}) == c::day{1};
        }
        case 21: {  // day::~day
            static_assert(s::is_trivially_destructible_v<c::day> && s::is_nothrow_destructible_v<c::day>);
            union {
                c::day value;
            } slot{c::day{32 + u}};
            const bool invalid = !slot.value.ok();
            slot.value.~day();
            return invalid;
        }
        case 22: {  // days
            static_assert(c::days::period::num == 86400 && c::days::period::den == 1);
            return c::duration_cast<c::seconds>(c::days{-1 + delta}).count() == -86400 &&
                c::days{delta} == c::days::zero();
        }
        case 23: {  // duration
            static_assert(!s::is_constructible_v<ticks, c::milliseconds>);
            return ticks{}.count() == 0 && ticks{-3 + delta}.count() == -3;
        }
        case 24: {  // duration::count
            return ticks{delta}.count() == 0 && ticks{-1 + delta}.count() == -1;
        }
        case 25: {  // duration::duration
            static_assert(!s::is_constructible_v<ticks, float> && !s::is_convertible_v<int, ticks>);
            const c::milliseconds ms{c::seconds{-1 + delta}};
            const ticks source{-3 + delta};
            const ticks copy{source};
            return ticks{}.count() == 0 && copy.count() == -3 && ms.count() == -1000;
        }
        case 26: {  // duration::max
            using d = c::duration<signed char>;
            return d::max().count() == s::numeric_limits<signed char>::max() &&
                d{static_cast<signed char>(126 + delta)} < d::max();
        }
        case 27: {  // duration::min
            using d = c::duration<signed char>;
            return d::min().count() == s::numeric_limits<signed char>::lowest() &&
                d{static_cast<signed char>(-127 + delta)} > d::min() && c::duration<unsigned>::min().count() == 0;
        }
        case 28: {  // duration::operator%=
            ticks t{-7 + delta};
            return &(t %= 3) == &t && t.count() == -1 && (t %= ticks{-1}).count() == 0;
        }
        case 29: {  // duration::operator*=
            ticks t{-3 + delta};
            return &(t *= -2) == &t && t.count() == 6 && (t *= 0).count() == 0;
        }
        case 30: {  // duration::operator+
            const ticks t{-1 + delta};
            return (+t).count() == -1 && (+ticks{delta}).count() == 0 && (t + c::milliseconds{500}).count() == -500;
        }
        case 31: {  // duration::operator++
            ticks t{-1 + delta};
            return &(++t) == &t && t.count() == 0 && (t++).count() == 0 && t.count() == 1;
        }
        case 32: {  // duration::operator+=
            ticks t{-2 + delta};
            return &(t += ticks{2}) == &t && t.count() == 0 && (t += ticks{-1}).count() == -1;
        }
        case 33: {  // duration::operator-
            const ticks t{-1 + delta};
            return (-t).count() == 1 && (-ticks{delta}).count() == 0 && (t - c::milliseconds{-1500}).count() == 500;
        }
        case 34: {  // duration::operator--
            ticks t{1 + delta};
            return &(--t) == &t && t.count() == 0 && (t--).count() == 0 && t.count() == -1;
        }
        case 35: {  // duration::operator-=
            ticks t{1 + delta};
            return &(t -= ticks{1}) == &t && t.count() == 0 && (t -= ticks{-1}).count() == 1;
        }
        case 36: {  // duration::operator/=
            ticks t{-7 + delta};
            return &(t /= 2) == &t && t.count() == -3 && (t /= -4).count() == 0;
        }
        case 37: {  // duration::period
            using d = c::duration<int, s::ratio<2, 2000>>;
            static_assert(s::is_same_v<d::period, s::milli> && !s::is_same_v<d::period, s::ratio<1>>);
            return c::duration_cast<d>(ticks{-1 + delta}).count() == -1000;
        }
        case 38: {  // duration::rep
            using signed_ticks = c::duration<signed char>;
            static_assert(
                s::is_same_v<signed_ticks::rep, signed char> && !s::is_same_v<signed_ticks::rep, unsigned char>);
            return signed_ticks{static_cast<signed char>(delta - 1)}.count() == -1;
        }
        case 39: {  // duration::zero
            return ticks::zero().count() == 0 && ticks::zero() != ticks{-1 + delta} &&
                c::duration<unsigned>::zero().count() == 0;
        }
        case 40: {  // duration_cast
            return c::duration_cast<c::seconds>(c::milliseconds{-999 + delta}).count() == 0 &&
                c::duration_cast<c::seconds>(c::milliseconds{-1001 + delta}).count() == -1 &&
                c::duration_cast<c::milliseconds>(ticks{-1 + delta}).count() == -1000;
        }
        case 41: {  // duration_values
            return c::duration_values<signed char>::min() < 0 && c::duration_values<unsigned char>::min() == 0 &&
                c::duration_values<unsigned char>::max() == 255;
        }
        case 42: {  // duration_values::max
            return c::duration_values<signed char>::max() == 127 && c::duration_values<unsigned char>::max() == 255;
        }
        case 43: {  // duration_values::min
            return c::duration_values<signed char>::min() == -128 && c::duration_values<unsigned char>::min() == 0;
        }
        case 44: {  // duration_values::zero
            return c::duration_values<signed char>::zero() == 0 && c::duration_values<unsigned char>::zero() == 0 &&
                c::duration_values<signed char>::zero() != -1 + delta;
        }
        case 45: {  // floor
            return c::floor<c::seconds>(c::milliseconds{-1001 + delta}).count() == -2 &&
                c::floor<c::seconds>(c::milliseconds{1000 + delta}).count() == 1 &&
                c::floor<c::seconds>(local_ms{c::milliseconds{-1 + delta}}).time_since_epoch().count() == -1;
        }
        case 46: {  // hh_mm_ss
            const parts before{c::milliseconds{-1 + delta}};
            const parts zero{};
            return before.is_negative() && before.subseconds().count() == 1 && !zero.is_negative() &&
                zero.to_duration().count() == 0;
        }
        case 47: {  // hh_mm_ss::fractional_width
            using thirds = c::hh_mm_ss<c::duration<int, s::ratio<1, 3>>>;
            using eighths = c::hh_mm_ss<c::duration<int, s::ratio<1, 8>>>;
            return c::hh_mm_ss<c::seconds>::fractional_width == 0 && eighths::fractional_width == 3 &&
                thirds::fractional_width == 6;
        }
        case 48: {  // hh_mm_ss::hh_mm_ss
            static_assert(!s::is_convertible_v<c::milliseconds, parts>);
            const parts whole{c::milliseconds{-3600000 + delta}};
            return parts{}.to_duration().count() == 0 && whole.is_negative() && whole.hours().count() == 1 &&
                whole.minutes().count() == 0;
        }
        case 49: {  // hh_mm_ss::hours
            return parts{c::milliseconds{-3599999 + delta}}.hours().count() == 0 &&
                parts{c::milliseconds{-3600000 + delta}}.hours().count() == 1;
        }
        case 50: {  // hh_mm_ss::minutes
            return parts{c::milliseconds{-3599999 + delta}}.minutes().count() == 59 &&
                parts{c::milliseconds{-3600000 + delta}}.minutes().count() == 0;
        }
        case 51: {  // hh_mm_ss::seconds
            return parts{c::milliseconds{-59999 + delta}}.seconds().count() == 59 &&
                parts{c::milliseconds{-60000 + delta}}.seconds().count() == 0;
        }
        case 52: {  // hh_mm_ss::subseconds
            return parts{c::milliseconds{-999 + delta}}.subseconds().count() == 999 &&
                parts{c::milliseconds{-1000 + delta}}.subseconds().count() == 0;
        }
        case 53: {  // hh_mm_ss::is_negative
            return parts{c::milliseconds{-1 + delta}}.is_negative() && !parts{c::milliseconds{delta}}.is_negative() &&
                !parts{c::milliseconds{1 + delta}}.is_negative();
        }
        case 54: {  // hh_mm_ss::precision
            using d = c::duration<int, s::ratio<1, 8>>;
            using f = c::hh_mm_ss<d>;
            static_assert(s::is_same_v<typename f::precision::period, s::milli>);
            return f{d{-1 + delta}}.to_duration().count() == -125 && f{d{delta}}.to_duration().count() == 0;
        }
        case 55: {  // hh_mm_ss::to_duration
            return parts{c::milliseconds{-86400001 + delta}}.to_duration().count() == -86400001 &&
                parts{}.to_duration().count() == 0;
        }
        case 56: {  // hours
            static_assert(c::hours::period::num == 3600 && c::hours::period::den == 1);
            return c::duration_cast<c::seconds>(c::hours{-1 + delta}).count() == -3600 &&
                c::hours{delta} == c::hours::zero();
        }
        case 57: {  // is_am
            return !c::is_am(c::hours{-1 + delta}) && c::is_am(c::hours{delta}) && c::is_am(c::hours{11 + delta}) &&
                !c::is_am(c::hours{12 + delta});
        }
        case 58: {  // is_pm
            return !c::is_pm(c::hours{11 + delta}) && c::is_pm(c::hours{12 + delta}) &&
                c::is_pm(c::hours{23 + delta}) && !c::is_pm(c::hours{24 + delta});
        }
        case 59: {  // last
            const c::year y{1900 + delta};
            return (y / c::February / c::last).day() == c::day{28} &&
                (c::year{2000 + delta} / c::February / c::last).day() == c::day{29};
        }
        case 60: {  // last_spec
            const c::last_spec tag{};
            static_assert(!s::is_constructible_v<c::last_spec, int>);
            return (c::month{12 + u} / tag).ok() && !(c::month{13 + u} / tag).ok();
        }
        case 61: {  // last_spec::last_spec
            c::last_spec tag{};
            const c::last_spec copy{tag};
            static_assert(!s::is_constructible_v<c::last_spec, c::day>);
            return (c::year{1900 + delta} / c::April / copy).day() == c::day{30} && !(c::month{u} / tag).ok();
        }
        case 62: {  // local_days
            static_assert(!s::is_convertible_v<c::local_days, c::sys_days>);
            const c::local_days p{c::days{-1 + delta}};
            return c::year_month_day{p} == (c::year{1969} / c::December / 31) &&
                (p + c::days{1}).time_since_epoch().count() == 0;
        }
        case 63: {  // local_seconds
            static_assert(!s::is_convertible_v<c::local_seconds, c::sys_seconds>);
            const c::local_seconds p{c::seconds{-1 + delta}};
            return p.time_since_epoch().count() == -1 && (p + c::seconds{1}).time_since_epoch().count() == 0;
        }
        case 64: {  // local_t
            static_assert(
                s::is_same_v<c::local_seconds::clock, c::local_t> && !s::is_same_v<c::local_t, c::system_clock>);
            return c::time_point<c::local_t, c::seconds>{c::seconds{delta - 1}} == c::local_seconds{c::seconds{-1}};
        }
        case 65: {  // local_time
            static_assert(s::is_same_v<local_ms::clock, c::local_t> && !s::is_convertible_v<local_ms, c::sys_seconds>);
            const local_ms p{c::milliseconds{-1 + delta}};
            return p.time_since_epoch().count() == -1 && (p + c::milliseconds{1}).time_since_epoch().count() == 0;
        }
        case 66: {  // make12
            return c::make12(c::hours{delta}).count() == 12 && c::make12(c::hours{12 + delta}).count() == 12 &&
                c::make12(c::hours{13 + delta}).count() == 1 && c::make12(c::hours{23 + delta}).count() == 11;
        }
        default:
            return false;
    }
}
}  // namespace asc_stl_test_chrono::boundaries
