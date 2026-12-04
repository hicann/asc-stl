# FLT_EVAL_METHOD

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

`FLT_EVAL_METHOD` indicates the precision method used for the evaluation of floating-point expressions.

Standard semantics reference: [cppreference `cfloat`](https://en.cppreference.com/w/cpp/header/cfloat).

## Declaration

Use `FLT_EVAL_METHOD` without parentheses. On 950PR the expression has type `int`.

## Constraints

This macro describes how intermediate results are evaluated. The declared types of variables stay the same.

## Example

`out` points to global memory with room for one `int`. This integer describes intermediate evaluation precision. Zero uses the expression type, 1 evaluates float and double at double precision, 2 uses long double, and −1 means indeterminate. The output is the device compiler's mode. The expected output for this 950PR build is `[0]`.

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_flt_eval_method(__gm__ int* out)
{
    const int mode = FLT_EVAL_METHOD;
    out[0] = mode;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
