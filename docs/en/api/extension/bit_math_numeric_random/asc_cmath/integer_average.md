# asc::integer_average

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

Averages two integers of the same type. Combines half-quotients and corrects the remainder using R, avoiding overflow of a + b.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<rounding_mode R, class T> T integer_average(T a, T b) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | `T` is `signed char`, `short`, `int`, `long`, `long long` or the corresponding unsigned type. |
| `a`, `b` | Two input integers of the same type. |
| `R` | Compile-time rounding mode: nearest even, toward zero, toward positive infinity or toward negative infinity. |

## Return Value

Returns the exact mean rounded according to `R` as `T`.

## Constraints

Call in a 950 SIMT thread. R accepts nearest_even, toward_zero, toward_positive or toward_negative.

## Example

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::integer_average<asc::rounding_mode::nearest_even>(5, 8);
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
