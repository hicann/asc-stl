# LDBL_MIN_EXP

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

For `long double`, `LDBL_MIN_EXP` gives one more than the smallest radix exponent of a positive normal value. For radix 2, the minimum positive normal equals 2 raised to (MIN_EXP−1). Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MIN_EXP` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

`out` points to global memory with room for 2 `int` values. The first output is the exponent for long double. The second checks agreement with `numeric_limits<long double>::min_exponent`. The expected 950PR output is `[-1021, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_ldbl_min_exp(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<long double>;
    out[0] = LDBL_MIN_EXP;
    out[1] = LDBL_MIN_EXP == limits::min_exponent;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
