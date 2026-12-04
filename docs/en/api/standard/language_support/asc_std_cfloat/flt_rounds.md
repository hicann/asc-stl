# FLT_ROUNDS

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

`FLT_ROUNDS` reports how floating-point addition rounds, as an int. Values 0, 1, 2 and 3 indicate rounding toward zero, to nearest, toward positive infinity and toward negative infinity, respectively. A value of −1 means indeterminate.

## Declaration

Use `FLT_ROUNDS` without parentheses. On 950PR the expression has type `int`.

## Constraints

The platform may obtain the mode through a compiler builtin. Read the macro where the mode is needed. Its value need not be a constant expression.

## Example

`out` points to global memory with room for one `int`. The kernel reads the rounding mode from the target implementation. This environment reports 1 for rounding to nearest. The macro alone does not specify the tie-breaking rule. The expected 950PR output is `[1]`.

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_cfloat_flt_rounds(__gm__ int* out)
{
    const int rounding = FLT_ROUNDS;
    out[0] = rounding;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
