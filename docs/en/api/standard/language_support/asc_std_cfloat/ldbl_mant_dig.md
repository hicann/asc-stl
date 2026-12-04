# LDBL_MANT_DIG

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

For `long double`, `LDBL_MANT_DIG` gives the number of radix digits in the significand, including its most significant digit. With radix 2 these digits are bits. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MANT_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

`out` points to global memory with room for 2 `int` values. The first output is the digit count for long double. The second checks agreement with `numeric_limits<long double>::digits`. The expected 950PR output is `[53, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_ldbl_mant_dig(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<long double>;
    out[0] = LDBL_MANT_DIG;
    out[1] = LDBL_MANT_DIG == limits::digits;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
