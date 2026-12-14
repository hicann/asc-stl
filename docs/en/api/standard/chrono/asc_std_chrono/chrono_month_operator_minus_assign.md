# asc::std::chrono::month::`operator-=`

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

`asc::std::chrono::month::operator-=` updates the current value in reverse by the given distance or operand.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::month`](chrono_month.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::month class; template parameters and other members are provided by the enclosing class.
constexpr month& operator-=(const months& value) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The number of months (a `months` duration whose count unit is months) subtracted from the current month; the result wraps around modulo 12 and stays within 1 to 12. |

## Return Value

| Return type | Description |
| --- | --- |
| `month &` | Returns a reference to the current object after the update, which can continue to take part in assignment or compound operations. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies month in that order. Advance or rewind the schedule in months. Report the field after the adjustment. Inputs [2, 2, 11] produce [1, 1, 10] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_operator_minus_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::month;
    Rule rule{asc::std::chrono::month{month}};
    rule -= asc::std::chrono::months{1};
    output[row] = static_cast<int>(static_cast<unsigned>(rule));
}
```

## Related APIs

- [`asc::std::chrono::month`](chrono_month.md)
- [API list for this header](asc_std_chrono.md)
