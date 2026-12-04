# LDBL_MIN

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

`LDBL_MIN` describes `long double` and gives its smallest positive normal value. See `LDBL_TRUE_MIN` for the smallest representable positive value, including subnormals. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MIN` without parentheses. On 950PR the expression has type `long double`.

## Constraints

The example compares `long double` constants at compile time. The kernel stores the results as `int` values.

## Example

Run on one AI Core with space for two int values at out in global memory. The 950PR device compiler uses binary64 for long double. At namespace scope the first check compares the macro with its exact hexadecimal value, `0x1p-1022L`. The second confirms that it is positive and below one. The kernel writes the two precomputed results. The expected 950PR output is `[1, 1]`.

```cpp
#include <asc/std/cfloat>

constexpr bool ldbl_min_exact = LDBL_MIN == 0x1p-1022L;
constexpr bool ldbl_min_range = LDBL_MIN > 0 && LDBL_MIN < 1;

extern "C" __global__ __vector__ void example_cfloat_ldbl_min(__gm__ int* out)
{
    out[0] = ldbl_min_exact;
    out[1] = ldbl_min_range;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
