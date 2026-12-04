# asc::std::imaxabs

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

Include `<asc/std/cinttypes>`.

`asc::std::imaxabs` takes a signed `intmax_t` value and returns its absolute value as `intmax_t`.

## Function Prototype

```cpp
namespace asc::std {
constexpr intmax_t imaxabs(intmax_t value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed `intmax_t` value whose absolute value is required. |

## Return Value

| Return type | Description |
| --- | --- |
| `intmax_t` | Returns the absolute value of a signed integer of the corresponding width. |

## Constraints

The mathematical magnitude must fit intmax_t. On 950PR, exclude or separately handle the most negative value before calling. There is no overflow status return.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. The magnitudes of −17, zero, and 17 are 17, 0, and 17. Negating the largest positive value still leaves an input whose magnitude is representable. The next smaller input on this device is the most negative value. Its magnitude does not fit, so the example excludes it. Expected output: `[17, 0, 17, 1]`.

```cpp
#include <asc/std/cinttypes>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxabs(__gm__ int* out)
{
    using T = s::intmax_t;
    constexpr T highest = s::numeric_limits<T>::max();
    out[0] = static_cast<int>(s::imaxabs(T{-17}));
    out[1] = static_cast<int>(s::imaxabs(T{0}));
    out[2] = static_cast<int>(s::imaxabs(T{17}));
    out[3] = s::imaxabs(-highest) == highest;
}
```


## Related APIs

- [API list for this header](asc_std_cinttypes.md)
