# asc::std::chrono::year_month_day::operator local_days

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

`asc::std::chrono::year_month_day::operator local_days` is provided by `<asc/std/chrono>`; it converts to a time point at local-epoch day precision. The interface follows the semantics of the corresponding C++ standard facility; the language modes and call locations of ASC-STL are subject to the declaration on this page.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`year_month_day`](chrono_year_month_day.md).

```cpp
[[nodiscard]] explicit constexpr operator local_days() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::chrono::local_days` | A day-precision time point of this date on the local calendar time line. The conversion does not query time zones. |

## Constraints

- The converted value is identical to the system epoch day count; only the type targets the local epoch.

## Example

Each schedule record supplies year, month, day in that order. Resolve the rule to an epoch-day ordinal for daily partitioning. Inputs [2024, 2, 29, 2025, 2, 14, 2025, 11, 2] produce [19782, 20133, 20394] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_day_operator_local_days(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[3 * row];
    const unsigned month = static_cast<unsigned>(input[3 * row + 1]);
    const unsigned day = static_cast<unsigned>(input[3 * row + 2]);
    using Rule = asc::std::chrono::year_month_day;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::day{day}};
    const auto dispatch = static_cast<asc::std::chrono::local_days>(rule);
    output[row] = static_cast<int>(dispatch.time_since_epoch().count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
