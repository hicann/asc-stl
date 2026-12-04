# DECIMAL_DIG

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

Header: `<asc/std/cfloat>`.

`DECIMAL_DIG` gives the number of decimal significant digits required for round-trip conversion of floating-point values.

Standard semantics reference: [cppreference `cfloat`](https://en.cppreference.com/w/cpp/header/cfloat).

## Declaration

Use `DECIMAL_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

`out` points to global memory with room for 2 `int` values. DECIMAL_DIG gives a sufficient number of significant decimal digits for a round trip from the widest floating-point type. Its value covers both DBL_DECIMAL_DIG and LDBL_DECIMAL_DIG, so both comparisons write 1. Expected output in order: `[1, 1]`.

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_decimal_dig(__gm__ int* out)
{
    out[0] = DECIMAL_DIG >= DBL_DECIMAL_DIG;
    out[1] = DECIMAL_DIG >= LDBL_DECIMAL_DIG;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
