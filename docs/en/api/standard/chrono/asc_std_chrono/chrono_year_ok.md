# asc::std::chrono::year::ok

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

`asc::std::chrono::year::ok` determines whether the current calendar field combination represents a valid date.

`year` contains only the year field: it returns `true` when the stored value is between `year::min()` and `year::max()` (value range `[-32767, 32767]`), otherwise it returns `false`.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::year`](chrono_year.md).

```cpp
// Excerpt of the declaration inside class asc::std::chrono::year; template parameters and other members are provided by the owning class.
[[nodiscard]] constexpr bool ok() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` if the condition holds, otherwise `false`. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies year in that order. Validate the calendar rule before dispatch, emitting one for a valid rule or zero for an invalid rule. Inputs [2024, 2025, -32768] produce [1, 1, 0] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_ok(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[row];
    using Rule = asc::std::chrono::year;
    Rule rule{asc::std::chrono::year{year}};
    output[row] = rule.ok() ? 1 : 0;
}
```

## Related APIs

- [`asc::std::chrono::year`](chrono_year.md)
- [API list for this header](asc_std_chrono.md)
