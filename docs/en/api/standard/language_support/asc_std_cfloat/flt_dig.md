# FLT_DIG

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

Include `<asc/std/cfloat>`.

For `float`, `FLT_DIG` gives the number of significant decimal digits guaranteed to survive conversion from decimal to this type and back within its normal range with correct rounding.

## Declaration

Use `FLT_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

`out` points to global memory with room for 2 `int` values. The first output is the digit count for float. The second checks agreement with `numeric_limits<float>::digits10`. The expected 950PR output is `[6, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_flt_dig(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<float>;
    out[0] = FLT_DIG;
    out[1] = FLT_DIG == limits::digits10;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
