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

#ifndef asc_stl_lib_guard_test_cases_asc_std_chrono_calendar_composite_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_chrono_calendar_composite_boundaries_h

#include <asc/std/chrono>
#include "calendar_member_boundaries.h"

namespace asc_stl_test_chrono::composite_boundaries {
namespace c = ::asc::std::chrono;

asc_stl_lib_api int year_and_month(int d)
{
    const c::year_month invalid{c::year{2000 + d}, c::month{0}};
    if (invalid.month() != c::month{0} || invalid.year() != c::year{2000} || invalid.ok())
        return 1;
    c::year_month ym{c::year{-1 + d}, c::December};
    if (&(ym += c::months{1}) != &ym || ym.year() != c::year{0} || ym.month() != c::January || !ym.ok())
        return 2;
    if (&(ym -= c::months{1}) != &ym || ym.year() != c::year{-1} || ym.month() != c::December)
        return 3;
    if (&(ym += c::years{2}) != &ym || ym.year() != c::year{1} || &(ym -= c::years{2}) != &ym ||
        ym.year() != c::year{-1} || ym.month() != c::December)
        return 4;
    return member_boundaries::destroy_calendar(ym, true) && member_boundaries::destroy_calendar(invalid, false) ? 0 : 5;
}

template <class DateType, class LeapType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_date_assignment(DateType& date, LeapType& leap)
{
    if (&(date = leap) != &date || date != leap || &(date += c::years{1}) != &date || date.ok() ||
        date.day() != c::day{29} || &(date -= c::years{1}) != &date || date != leap)
        return 3;
    return 0;
}

asc_stl_lib_api int dates(int d)
{
    const c::year_month_day leap{c::year{2000 + d}, c::February, c::day{29}};
    const c::year_month_day century{c::year{1900 + d}, c::February, c::day{29}};
    if (!leap.ok() || century.ok() || century.day() != c::day{29} || century.month() != c::February ||
        century.year() != c::year{1900})
        return 1;
    c::year_month_day date{c::sys_days{c::days{-1 + d}}};
    const c::year_month_day local{c::local_days{c::days{-1 + d}}};
    if (date != c::year{1969} / c::December / 31 || date != local)
        return 2;
    if (const int failure = check_date_assignment(date, leap))
        return failure;
    date = c::year{2024 + d} / c::January / 31;
    if (&(date += c::months{1}) != &date || date.ok() || date.month() != c::February || date.day() != c::day{31})
        return 4;
    if (&(date -= c::months{1}) != &date || date != c::year{2024} / c::January / 31 || !date.ok())
        return 5;
    return member_boundaries::destroy_calendar(leap, true) && member_boundaries::destroy_calendar(century, false) ? 0 :
                                                                                                                    6;
}

template <class DateType, class LeapType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_last_day_arithmetic(DateType& date, LeapType& leap)
{
    if (&(date -= c::years{100}) != &date || date.day() != c::day{28} || &(date += c::years{100}) != &date ||
        date.day() != c::day{29})
        return 3;
    if (&(date -= c::months{2}) != &date || date.year() != c::year{1999} || date.month() != c::December ||
        date.day() != c::day{31} || &(date += c::months{2}) != &date || date != leap)
        return 4;
    return 0;
}

asc_stl_lib_api int last_day(int d)
{
    using date_type = c::year_month_day_last;
    const date_type leap{c::year{2000 + d}, c::February / c::last};
    const date_type invalid{c::year{1900 + d}, c::month{13} / c::last};
    if (!leap.ok() || leap.day() != c::day{29} || invalid.ok() || invalid.month() != c::month{13} ||
        invalid.month_day_last().month() != c::month{13})
        return 1;
    date_type date{c::year{1900 + d}, c::February / c::last};
    if (date.day() != c::day{28} || &(date = leap) != &date || date.year() != c::year{2000} ||
        date.month_day_last() != c::February / c::last)
        return 2;
    if (const int failure = check_last_day_arithmetic(date, leap))
        return failure;
    if (&(date = date_type{invalid}) != &date || date.ok() || date.month() != c::month{13})
        return 5;
    return member_boundaries::destroy_calendar(leap, true) && member_boundaries::destroy_calendar(invalid, false) ? 0 :
                                                                                                                    6;
}

template <class DateType, class FifthType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_indexed_weekday_arithmetic(DateType& date, FifthType& fifth)
{
    if (&(date = fifth) != &date || date != fifth || &(date += c::years{1}) != &date || date.ok() ||
        date.weekday_indexed() != c::Thursday[5] || &(date -= c::years{1}) != &date || date != fifth)
        return 3;
    if (&(date -= c::months{2}) != &date || date.year() != c::year{2023} || date.month() != c::December || date.ok() ||
        &(date += c::months{2}) != &date || date != fifth)
        return 4;
    return 0;
}

asc_stl_lib_api int indexed_weekday(int d)
{
    using date_type = c::year_month_weekday;
    const date_type fifth{c::year{2024 + d}, c::February, c::Thursday[5]};
    const date_type missing{c::year{2024 + d}, c::February, c::Monday[5]};
    if (!fifth.ok() || missing.ok() || fifth.index() != 5 || fifth.weekday() != c::Thursday ||
        fifth.weekday_indexed() != c::Thursday[5] || missing.weekday_indexed() != c::Monday[5])
        return 1;
    const c::sys_days epoch{c::days{-1 + d}};
    date_type date{epoch};
    const date_type local{c::local_days{c::days{-1 + d}}};
    if (date != local || date.year() != c::year{1969} || date.month() != c::December ||
        date.weekday() != c::Wednesday || date.index() != 5)
        return 2;
    if (const int failure = check_indexed_weekday_arithmetic(date, fifth))
        return failure;
    if (&(date = date_type{missing}) != &date || date.ok() || date.index() != 5)
        return 5;
    return member_boundaries::destroy_calendar(fifth, true) && member_boundaries::destroy_calendar(missing, false) ? 0 :
                                                                                                                     6;
}

template <class DateType, class LeapType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_last_weekday_arithmetic(DateType& date, LeapType& leap)
{
    if (&(date = leap) != &date || date.weekday() != c::Thursday || date.weekday_last() != c::Thursday[c::last] ||
        c::year_month_day{c::sys_days{date}}.day() != c::day{29})
        return 2;
    if (&(date += c::years{1}) != &date || date.year() != c::year{2025} || date.month() != c::February ||
        c::year_month_day{c::sys_days{date}}.day() != c::day{27} || &(date -= c::years{1}) != &date || date != leap)
        return 3;
    if (&(date -= c::months{2}) != &date || date.year() != c::year{2023} || date.month() != c::December ||
        c::year_month_day{c::sys_days{date}}.day() != c::day{28} || &(date += c::months{2}) != &date || date != leap)
        return 4;
    return 0;
}

asc_stl_lib_api int last_weekday(int d)
{
    using date_type = c::year_month_weekday_last;
    const date_type leap{c::year{2024 + d}, c::February, c::Thursday[c::last]};
    const date_type invalid{c::year{2024 + d}, c::February, c::weekday{8}[c::last]};
    if (!leap.ok() || invalid.ok() || invalid.weekday() != c::weekday{8} ||
        invalid.weekday_last().weekday() != c::weekday{8})
        return 1;
    date_type date{invalid};
    if (const int failure = check_last_weekday_arithmetic(date, leap))
        return failure;
    if (&(date = date_type{invalid}) != &date || date.ok())
        return 5;
    return member_boundaries::destroy_calendar(leap, true) && member_boundaries::destroy_calendar(invalid, false) ? 0 :
                                                                                                                    6;
}

asc_stl_lib_api int intervals_and_literals(int d)
{
    using ::asc::std::chrono::operator"" d;
    using ::asc::std::chrono::operator"" y;
    if (c::duration_cast<c::days>(c::years{400 + d}).count() != 146097 ||
        c::duration_cast<c::days>(c::years{-400 + d}).count() != -146097)
        return 1;
#if __cplusplus >= 202002L
    static_assert(31d == c::day{31} && 2024y == c::year{2024});
#endif
    if (operator"" d(0ULL).ok() || !operator"" d(1ULL).ok() || !operator"" d(31ULL).ok() || operator"" d(32ULL).ok())
        return 2;
    if (!operator"" y(0ULL).ok() || -operator"" y(32767ULL) != c::year::min() ||
                                    operator"" y(32767ULL) != c::year::max() || operator"" y(32768ULL).ok())
        return 3;
    return 0;
}

asc_stl_lib_api int check(int delta)
{
    const int results[] = {year_and_month(delta), dates(delta), last_day(delta), indexed_weekday(delta),
        last_weekday(delta), intervals_and_literals(delta)};
    for (int i = 0; i != 6; ++i) {
        if (results[i] != 0)
            return 10 * i + results[i];
    }
    return 0;
}
}  // namespace asc_stl_test_chrono::composite_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_chrono_calendar_composite_boundaries_h
