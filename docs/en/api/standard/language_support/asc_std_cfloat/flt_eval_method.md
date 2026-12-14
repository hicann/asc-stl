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

### SIMT programming: Match calibration evaluation settings

Calibration metadata records the evaluation method used to generate each coefficient set. Select sets with a known evaluation method matching the current target for replay. On the tested 950PR configuration, input `[-1, 0, 1, 2]` produces `[0, 1, 0, 0]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_flt_eval_method(const int* expected_method, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = FLT_EVAL_METHOD >= 0 && expected_method[i] == FLT_EVAL_METHOD;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
