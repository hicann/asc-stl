# asc::std::chrono::year_month_weekday_last::year_month_weekday_last

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/chrono>`.

`asc::std::chrono::year_month_weekday_last::year_month_weekday_last` initializes a `year_month_weekday_last` object according to the construction forms listed on this page.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

### Prototype 1

```cpp
constexpr year_month_weekday_last(const chrono::year& year_value, const chrono::month& month_value, const chrono::weekday_last& weekday_last_value) noexcept;
```

### Prototype 2

```cpp
constexpr year_month_weekday_last(const year_month_weekday_last& year_value);
```

### Prototype 3

```cpp
constexpr year_month_weekday_last(year_month_weekday_last&& year_value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `year_value` | Input | The year value; -32767 to 32767 is the valid range, and positive values denote AD years. |
| `month_value` | Input | The month value, where 1 to 12 denote January through December. |
| `weekday_last_value` | Input | The month-end weekday descriptor (weekday_last), specifying the last occurrence of the weekday in that month. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `year_value` | Input | The year_month_weekday_last object used for copy construction. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `year_value` | Input | The year_month_weekday_last object used for move construction; the implicit move of these scalar fields preserves the source field values. |

## Return Value

No return value.

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies year, month, weekday in that order. Resolve the rule to an epoch-day ordinal for daily partitioning. Inputs [2024, 2, 4, 2025, 2, 5, 2025, 11, 0] produce [19782, 20147, 20422] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_last_year_month_weekday_last(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[3 * row];
    const unsigned month = static_cast<unsigned>(input[3 * row + 1]);
    const unsigned weekday = static_cast<unsigned>(input[3 * row + 2]);
    using Rule = asc::std::chrono::year_month_weekday_last;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[asc::std::chrono::last]};
    const auto dispatch = static_cast<asc::std::chrono::sys_days>(rule);
    output[row] = static_cast<int>(dispatch.time_since_epoch().count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
