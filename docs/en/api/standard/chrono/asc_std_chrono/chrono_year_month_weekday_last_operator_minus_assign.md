# asc::std::chrono::year_month_weekday_last::`operator-=`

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

`asc::std::chrono::year_month_weekday_last::operator-=` updates the current value in reverse by the given distance or operand.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::year_month_weekday_last`](chrono_year_month_weekday_last.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::chrono::year_month_weekday_last; template parameters and other members are provided by the owning class.
constexpr year_month_weekday_last& operator-=(const months& offset) noexcept;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::chrono::year_month_weekday_last; template parameters and other members are provided by the owning class.
constexpr year_month_weekday_last& operator-=(const years& offset) noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `offset` | Input | The signed number of months to subtract; a negative value is equivalent to adding months in the reverse direction. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `offset` | Input | The signed number of years to subtract, in units of years; the month remains unchanged. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `year_month_weekday_last &` | Returns a reference to the current object after the update, which can continue to be used for assignment or compound operations. |
| Prototype 2 | `year_month_weekday_last &` | Returns a reference to the current object after the update, which can continue to be used for assignment or compound operations. |

## Constraints

- The weekday and its index or month-end tag are preserved; the 5th date with the same weekday may not fall within the resulting month and must be checked with ok().
- Operations and intermediate values must be representable.

## Example

Each schedule record supplies year, month, weekday in that order. Advance or rewind the schedule in months. Report the field after the adjustment. Inputs [2024, 2, 4, 2025, 2, 5, 2025, 11, 0] produce [1, 1, 10] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_last_operator_minus_assign(const int* input, int* output, unsigned count)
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
    rule -= asc::std::chrono::months{1};
    output[row] = static_cast<int>(static_cast<unsigned>(rule.month()));
}
```

## Related APIs

- [`asc::std::chrono::year_month_weekday_last`](chrono_year_month_weekday_last.md)
- [API list for this header](asc_std_chrono.md)
