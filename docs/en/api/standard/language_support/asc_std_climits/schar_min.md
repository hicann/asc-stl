# SCHAR_MIN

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

Include `<asc/std/climits>`.

`SCHAR_MIN` is the inclusive lower bound of the integer type `signed char` on the target.

## Declaration

Use `SCHAR_MIN` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `SCHAR_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

`out` points to global memory with room for 2 `int` values. The kernel compares the bound with `numeric_limits<signed char>::lowest()`, then moves one unit toward the interior. Both comparisons are true and stay within the representable range. The expected 950PR output is `[1, 1]`.

```cpp
#include <asc/std/climits>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_climits_schar_min(__gm__ int* out)
{
    using T = signed char;
    const T edge = SCHAR_MIN;
    out[0] = edge == asc::std::numeric_limits<T>::lowest();
    out[1] = edge + 1 > edge;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
