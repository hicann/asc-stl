# asc::std::chrono::make12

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

`asc::std::chrono::make12` converts a 24-hour clock value to the 12-hour clock representation.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

```cpp
namespace asc::std::chrono {
[[nodiscard]] constexpr hours make12(const hours& value) noexcept;
} // namespace asc::std::chrono
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The hour (hours, with a count unit of hours) expressed in the 24-hour clock, taking values 0 to 23; returns the corresponding hour from 1 to 12 in the 12-hour clock. |

## Return Value

| Return type | Description |
| --- | --- |
| `hours` | Returns the converted 12-hour clock or 24-hour clock hour value. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Convert each 24-hour schedule field to its 12-hour representation. Inputs [0, 12, 13, 23] produce [12, 12, 1, 11] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_make12(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const asc::std::chrono::hours tick{input[row]};
    output[row] = static_cast<int>(asc::std::chrono::make12(tick).count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
