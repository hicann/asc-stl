# asc::std::chrono::month_weekday::weekday_indexed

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

`asc::std::chrono::month_weekday::weekday_indexed` returns the weekday field with the specified index.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::month_weekday`](chrono_month_weekday.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::month_weekday class; template parameters and other members are provided by the enclosing class.
[[nodiscard]] constexpr chrono::weekday_indexed weekday_indexed() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `chrono::weekday_indexed` | Returns the weekday field with the specified index. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies month, weekday, index in that order. Extract the nested index of the rule as a grouping key. Inputs [2, 4, 5, 2, 5, 2, 11, 0, 1] produce [5, 2, 1] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_weekday_weekday_indexed(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[3 * row]);
    const unsigned weekday = static_cast<unsigned>(input[3 * row + 1]);
    const unsigned index = static_cast<unsigned>(input[3 * row + 2]);
    using Rule = asc::std::chrono::month_weekday;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[index]};
    output[row] = static_cast<int>(rule.weekday_indexed().index());
}
```

## Related APIs

- [`asc::std::chrono::month_weekday`](chrono_month_weekday.md)
- [API list for this header](asc_std_chrono.md)
