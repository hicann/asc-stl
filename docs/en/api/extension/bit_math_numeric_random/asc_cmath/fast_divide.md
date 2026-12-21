# asc::fast_divide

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

Evaluates x / y with float division. This wrapper specifies no separate approximation bound.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
float fast_divide(float x, float y) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `x` | Floating-point dividend. |
| `y` | Floating-point divisor. |

## Return Value

Returns `x / y` as `float`.

## Constraints

Call in a 950 SIMT thread.

## Example

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::fast_divide(9.0f, 3.0f) == 3.0f;
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
