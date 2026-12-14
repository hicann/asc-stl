# asc::std::chrono::month_weekday_last::weekday_last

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

`asc::std::chrono::month_weekday_last::weekday_last` returns the field for the last occurrence of the specified weekday in the month.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::month_weekday_last`](chrono_month_weekday_last.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::month_weekday_last class; template parameters and other members are provided by the enclosing class.
[[nodiscard]] constexpr chrono::weekday_last weekday_last() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `chrono::weekday_last` | Returns the field for the last occurrence of the specified weekday in the month. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies month, weekday in that order. Extract the nested weekday of the rule as a grouping key. Inputs [2, 4, 2, 5, 11, 0] produce [4, 5, 0] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_weekday_last_weekday_last(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[2 * row]);
    const unsigned weekday = static_cast<unsigned>(input[2 * row + 1]);
    using Rule = asc::std::chrono::month_weekday_last;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[asc::std::chrono::last]};
    output[row] = static_cast<int>(rule.weekday_last().weekday().c_encoding());
}
```

## Related APIs

- [`asc::std::chrono::month_weekday_last`](chrono_month_weekday_last.md)
- [API list for this header](asc_std_chrono.md)
