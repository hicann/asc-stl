# asc::std::chrono::time_point::`operator-=`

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

`asc::std::chrono::time_point::operator-=` updates the current value in the opposite direction by the given distance or operand.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::time_point`](chrono_time_point.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::time_point class; template parameters and other members are provided by the enclosing class.
constexpr time_point<Clock, Duration>& operator-=(const duration& value);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The duration subtracted from the current time point; the timekeeping unit is determined by its period, and the result is still relative to the same Clock. |

## Return Value

| Return type | Description |
| --- | --- |
| `time_point<Clock, Duration> &` | Returns a reference to the updated current object, which can continue to be used for assignment or compound operations. |

## Constraints

- Supports user-defined clocks, value arithmetic, and the six explicit relational operators.

## Example

The Host supplies millisecond offsets from the epoch. Shift the boundary by 250 milliseconds. Inputs [1500, 2500, -1500] produce [1250, 2250, -1750] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_time_point_operator_minus_assign(const long long* input, long long* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Stamp = asc::std::chrono::time_point<asc::std::chrono::system_clock, asc::std::chrono::milliseconds>;
    Stamp edge{asc::std::chrono::milliseconds{input[row]}};
    edge -= Stamp::duration{250};
    output[row] = static_cast<long long>(edge.time_since_epoch().count());
}
```

## Related APIs

- [`asc::std::chrono::time_point`](chrono_time_point.md)
- [API list for this header](asc_std_chrono.md)
