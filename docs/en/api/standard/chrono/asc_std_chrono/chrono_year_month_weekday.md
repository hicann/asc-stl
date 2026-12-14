# asc::std::chrono::year_month_weekday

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

`asc::std::chrono::year_month_weekday` represents the n-th occurrence of a specified weekday in a month of a year; `ok()` also checks whether the 5th occurrence falls within that month.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Declaration

```cpp
namespace asc::std::chrono {
class year_month_weekday;
} // namespace asc::std::chrono
```

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies year, month, weekday, index in that order. Resolve the rule to an epoch-day ordinal for daily partitioning. Inputs [2024, 2, 4, 5, 2025, 2, 5, 2, 2025, 11, 0, 1] produce [19782, 20133, 20394] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[4 * row];
    const unsigned month = static_cast<unsigned>(input[4 * row + 1]);
    const unsigned weekday = static_cast<unsigned>(input[4 * row + 2]);
    const unsigned index = static_cast<unsigned>(input[4 * row + 3]);
    using Rule = asc::std::chrono::year_month_weekday;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[index]};
    const auto dispatch = static_cast<asc::std::chrono::sys_days>(rule);
    output[row] = static_cast<int>(dispatch.time_since_epoch().count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
