# FLT_EPSILON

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

`FLT_EPSILON` describes `float` and gives the gap between one and the next representable value above one. Adjacent values at other magnitudes may have different spacing.

## Declaration

Use `FLT_EPSILON` without parentheses. On 950PR the expression has type `float`.

## Constraints

The example compares `float` constants at compile time. The kernel stores the results as `int` values.

## Example

`out` points to global memory with room for 2 `int` values. Two compile-time comparisons check equality with `numeric_limits<float>::epsilon()` and confirm that the value is greater than zero and less than one. The kernel writes both results as integers. The expected 950PR output is `[1, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_flt_epsilon(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<float>;
    constexpr bool matches = FLT_EPSILON == limits::epsilon();
    constexpr bool in_range = FLT_EPSILON > 0 && FLT_EPSILON < 1;
    out[0] = matches;
    out[1] = in_range;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
