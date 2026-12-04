# FLT_MAX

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

`FLT_MAX` describes `float` and gives its largest finite value. An operation that exceeds this range may overflow.

## Declaration

Use `FLT_MAX` without parentheses. On 950PR the expression has type `float`.

## Constraints

The example compares `float` constants at compile time. The kernel stores the results as `int` values.

## Example

`out` points to global memory with room for 2 `int` values. Two compile-time comparisons check equality with `numeric_limits<float>::max()` and confirm that the value is greater than one and greater than the smallest positive normal value. The kernel writes both results as integers. The expected 950PR output is `[1, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_flt_max(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<float>;
    constexpr bool matches = FLT_MAX == limits::max();
    constexpr bool in_range = FLT_MAX > 1 && FLT_MAX > FLT_MIN;
    out[0] = matches;
    out[1] = in_range;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
