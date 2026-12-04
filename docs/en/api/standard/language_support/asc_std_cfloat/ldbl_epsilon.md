# LDBL_EPSILON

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

`LDBL_EPSILON` describes `long double` and gives the gap between one and the next representable value above one. Adjacent values at other magnitudes may have different spacing. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_EPSILON` without parentheses. On 950PR the expression has type `long double`.

## Constraints

The example compares `long double` constants at compile time. The kernel stores the results as `int` values.

## Example

Run on one AI Core with space for two int values at out in global memory. The 950PR device compiler uses binary64 for long double. At namespace scope the first check compares the macro with its exact hexadecimal value, `0x1p-52L`. The second confirms that it is positive and below one. The kernel writes the two precomputed results. The expected 950PR output is `[1, 1]`.

```cpp
#include <asc/std/cfloat>

constexpr bool ldbl_epsilon_exact = LDBL_EPSILON == 0x1p-52L;
constexpr bool ldbl_epsilon_range = LDBL_EPSILON > 0 && LDBL_EPSILON < 1;

extern "C" __global__ __vector__ void example_cfloat_ldbl_epsilon(__gm__ int* out)
{
    out[0] = ldbl_epsilon_exact;
    out[1] = ldbl_epsilon_range;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
