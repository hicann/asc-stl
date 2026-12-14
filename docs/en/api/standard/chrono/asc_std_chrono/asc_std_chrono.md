# Header asc/std/chrono

Provides clocks, time points, durations, and their operations

## Usage

```cpp
#include <asc/std/chrono>
```

The SIMT examples turn supplied durations and calendar fields into window IDs, routing flags or scheduled dates. system_clock describes time-point types and tick units here. The Host supplies observed timestamps. The SIMD example broadcasts one window descriptor to several shards.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::chrono::April](chrono_april.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::August](chrono_august.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::December](chrono_december.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::February](chrono_february.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::January](chrono_january.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::July](chrono_july.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::June](chrono_june.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::March](chrono_march.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::May](chrono_may.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::November](chrono_november.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::October](chrono_october.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::September](chrono_september.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::abs](chrono_abs.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::ceil](chrono_ceil.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day](chrono_day.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::day](chrono_day_day.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::ok](chrono_day_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::`operator++`](chrono_day_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::`operator+=`](chrono_day_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::`operator--`](chrono_day_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::`operator-=`](chrono_day_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::day::~day](chrono_day_destructor_day.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::days](chrono_days.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration](chrono_duration.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::count](chrono_duration_count.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::duration](chrono_duration_duration.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::max](chrono_duration_max.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::min](chrono_duration_min.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator%=`](chrono_duration_operator_modulo_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator*=`](chrono_duration_operator_multiply_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator+`](chrono_duration_operator_plus.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator++`](chrono_duration_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator+=`](chrono_duration_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator-`](chrono_duration_operator_minus.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator--`](chrono_duration_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator-=`](chrono_duration_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::`operator/=`](chrono_duration_operator_divide_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::period](chrono_duration_period.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::rep](chrono_duration_rep.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration::zero](chrono_duration_zero.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration_cast](chrono_duration_cast.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration_values](chrono_duration_values.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration_values::max](chrono_duration_values_max.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration_values::min](chrono_duration_values_min.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::duration_values::zero](chrono_duration_values_zero.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::floor](chrono_floor.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss](chrono_hh_mm_ss.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::fractional_width](chrono_hh_mm_ss_fractional_width.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::hh_mm_ss](chrono_hh_mm_ss_hh_mm_ss.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::hours](chrono_hh_mm_ss_hours.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::is_negative](chrono_hh_mm_ss_is_negative.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::minutes](chrono_hh_mm_ss_minutes.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::operator precision](chrono_hh_mm_ss_operator_precision.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::precision](chrono_hh_mm_ss_precision.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::seconds](chrono_hh_mm_ss_seconds.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::subseconds](chrono_hh_mm_ss_subseconds.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hh_mm_ss::to_duration](chrono_hh_mm_ss_to_duration.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::hours](chrono_hours.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::is_am](chrono_is_am.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::is_pm](chrono_is_pm.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::last](chrono_last.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::last_spec](chrono_last_spec.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::last_spec::last_spec](chrono_last_spec_last_spec.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::local_days](chrono_local_days.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::local_seconds](chrono_local_seconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::local_t](chrono_local_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::local_time](chrono_local_time.md) | Alias template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::make12](chrono_make12.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::make24](chrono_make24.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::microseconds](chrono_microseconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::milliseconds](chrono_milliseconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::minutes](chrono_minutes.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month](chrono_month.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::month](chrono_month_month.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::ok](chrono_month_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::`operator++`](chrono_month_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::`operator+=`](chrono_month_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::`operator--`](chrono_month_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month::`operator-=`](chrono_month_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day](chrono_month_day.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day::day](chrono_month_day_day.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day::month](chrono_month_day_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day::month_day](chrono_month_day_month_day.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day::ok](chrono_month_day_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day::~month_day](chrono_month_day_destructor_month_day.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day_last](chrono_month_day_last.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day_last::month](chrono_month_day_last_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day_last::month_day_last](chrono_month_day_last_month_day_last.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day_last::ok](chrono_month_day_last_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_day_last::~month_day_last](chrono_month_day_last_destructor_month_day_last.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday](chrono_month_weekday.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday::month](chrono_month_weekday_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday::month_weekday](chrono_month_weekday_month_weekday.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday::ok](chrono_month_weekday_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday::weekday_indexed](chrono_month_weekday_weekday_indexed.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday::~month_weekday](chrono_month_weekday_destructor_month_weekday.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last](chrono_month_weekday_last.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last::month](chrono_month_weekday_last_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last::month_weekday_last](chrono_month_weekday_last_month_weekday_last.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last::ok](chrono_month_weekday_last_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last::weekday_last](chrono_month_weekday_last_weekday_last.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::month_weekday_last::~month_weekday_last](chrono_month_weekday_last_destructor_month_weekday_last.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::months](chrono_months.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::nanoseconds](chrono_nanoseconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator!=`](chrono_operator_not_equal.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator%`](chrono_operator_modulo.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator*`](chrono_operator_multiply.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator+`](chrono_operator_plus.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator-`](chrono_operator_minus.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator/`](chrono_operator_divide.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator<`](chrono_operator_less.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator<=`](chrono_operator_less_equal.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator==`](chrono_operator_equal.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator>`](chrono_operator_greater.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::`operator>=`](chrono_operator_greater_equal.md) | Function template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::round](chrono_round.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::seconds](chrono_seconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::sys_days](chrono_sys_days.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::sys_seconds](chrono_sys_seconds.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::sys_time](chrono_sys_time.md) | Alias template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock](chrono_system_clock.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock::duration](chrono_system_clock_duration.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock::is_steady](chrono_system_clock_is_steady.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock::period](chrono_system_clock_period.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock::rep](chrono_system_clock_rep.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::system_clock::time_point](chrono_system_clock_time_point.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point](chrono_time_point.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::clock](chrono_time_point_clock.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::duration](chrono_time_point_duration.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::max](chrono_time_point_max.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::min](chrono_time_point_min.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::`operator++`](chrono_time_point_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::`operator+=`](chrono_time_point_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::`operator--`](chrono_time_point_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::`operator-=`](chrono_time_point_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::period](chrono_time_point_period.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::rep](chrono_time_point_rep.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::time_point](chrono_time_point_time_point.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point::time_since_epoch](chrono_time_point_time_since_epoch.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::time_point_cast](chrono_time_point_cast.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::treat_as_floating_point](chrono_treat_as_floating_point.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::treat_as_floating_point_v](chrono_treat_as_floating_point_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday](chrono_weekday.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::c_encoding](chrono_weekday_c_encoding.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::iso_encoding](chrono_weekday_iso_encoding.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::ok](chrono_weekday_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::`operator++`](chrono_weekday_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::`operator+=`](chrono_weekday_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::`operator--`](chrono_weekday_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::`operator-=`](chrono_weekday_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::`operator=`](chrono_weekday_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::operator\[\]](chrono_weekday_operator_subscript.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::weekday](chrono_weekday_weekday.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday::~weekday](chrono_weekday_destructor_weekday.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed](chrono_weekday_indexed.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed::index](chrono_weekday_indexed_index.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed::ok](chrono_weekday_indexed_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed::weekday](chrono_weekday_indexed_weekday.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed::weekday_indexed](chrono_weekday_indexed_weekday_indexed.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_indexed::~weekday_indexed](chrono_weekday_indexed_destructor_weekday_indexed.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_last](chrono_weekday_last.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_last::ok](chrono_weekday_last_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_last::weekday](chrono_weekday_last_weekday.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_last::weekday_last](chrono_weekday_last_weekday_last.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weekday_last::~weekday_last](chrono_weekday_last_destructor_weekday_last.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::weeks](chrono_weeks.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year](chrono_year.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::is_leap](chrono_year_is_leap.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::max](chrono_year_max.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::min](chrono_year_min.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::ok](chrono_year_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator+`](chrono_year_operator_plus.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator++`](chrono_year_operator_increment.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator+=`](chrono_year_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator-`](chrono_year_operator_minus.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator--`](chrono_year_operator_decrement.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::`operator-=`](chrono_year_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::year](chrono_year_year.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year::~year](chrono_year_destructor_year.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month](chrono_year_month.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::month](chrono_year_month_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::ok](chrono_year_month_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::`operator+=`](chrono_year_month_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::`operator-=`](chrono_year_month_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::year](chrono_year_month_year.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::year_month](chrono_year_month_year_month.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month::~year_month](chrono_year_month_destructor_year_month.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day](chrono_year_month_day.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::day](chrono_year_month_day_day.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::month](chrono_year_month_day_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::ok](chrono_year_month_day_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::operator local_days](chrono_year_month_day_operator_local_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::operator sys_days](chrono_year_month_day_operator_sys_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::`operator+=`](chrono_year_month_day_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::`operator-=`](chrono_year_month_day_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::`operator=`](chrono_year_month_day_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::year](chrono_year_month_day_year.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::year_month_day](chrono_year_month_day_year_month_day.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day::~year_month_day](chrono_year_month_day_destructor_year_month_day.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last](chrono_year_month_day_last.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::day](chrono_year_month_day_last_day.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::month](chrono_year_month_day_last_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::month_day_last](chrono_year_month_day_last_month_day_last.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::ok](chrono_year_month_day_last_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::operator local_days](chrono_year_month_day_last_operator_local_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::operator sys_days](chrono_year_month_day_last_operator_sys_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::`operator+=`](chrono_year_month_day_last_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::`operator-=`](chrono_year_month_day_last_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::`operator=`](chrono_year_month_day_last_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::year](chrono_year_month_day_last_year.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::year_month_day_last](chrono_year_month_day_last_year_month_day_last.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_day_last::~year_month_day_last](chrono_year_month_day_last_destructor_year_month_day_last.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday](chrono_year_month_weekday.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::index](chrono_year_month_weekday_index.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::month](chrono_year_month_weekday_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::ok](chrono_year_month_weekday_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::operator local_days](chrono_year_month_weekday_operator_local_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::operator sys_days](chrono_year_month_weekday_operator_sys_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::`operator+=`](chrono_year_month_weekday_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::`operator-=`](chrono_year_month_weekday_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::`operator=`](chrono_year_month_weekday_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::weekday](chrono_year_month_weekday_weekday.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::weekday_indexed](chrono_year_month_weekday_weekday_indexed.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::year](chrono_year_month_weekday_year.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::year_month_weekday](chrono_year_month_weekday_year_month_weekday.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday::~year_month_weekday](chrono_year_month_weekday_destructor_year_month_weekday.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last](chrono_year_month_weekday_last.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::month](chrono_year_month_weekday_last_month.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::ok](chrono_year_month_weekday_last_ok.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::operator local_days](chrono_year_month_weekday_last_operator_local_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::operator sys_days](chrono_year_month_weekday_last_operator_sys_days.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::`operator+=`](chrono_year_month_weekday_last_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::`operator-=`](chrono_year_month_weekday_last_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::`operator=`](chrono_year_month_weekday_last_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::weekday](chrono_year_month_weekday_last_weekday.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::weekday_last](chrono_year_month_weekday_last_weekday_last.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::year](chrono_year_month_weekday_last_year.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::year_month_weekday_last](chrono_year_month_weekday_last_year_month_weekday_last.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::year_month_weekday_last::~year_month_weekday_last](chrono_year_month_weekday_last_destructor_year_month_weekday_last.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::chrono::years](chrono_years.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""d](literals_chrono_literals_operator_literal_d.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""h](literals_chrono_literals_operator__h.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""min](literals_chrono_literals_operator__min.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""ms](literals_chrono_literals_operator__ms.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""ns](literals_chrono_literals_operator__ns.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""s](literals_chrono_literals_operator__s.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""us](literals_chrono_literals_operator__us.md) | Function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::chrono_literals::operator""y](literals_chrono_literals_operator_literal_y.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
