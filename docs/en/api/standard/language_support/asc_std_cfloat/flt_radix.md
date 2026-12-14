# FLT_RADIX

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

`FLT_RADIX` is the base used for the significand digits and exponent of floating-point types. The value 2 on this 950PR build means that the exponent scales the value by a power of two.

## Declaration

Use `FLT_RADIX` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Validate scale radices

A descriptor supplies the radix for each channel’s exponential scale. Mark channels whose radix matches the target floating-point format before direct exponent decoding. On the tested 950PR configuration, input `[1, 2, 10, 16]` produces `[0, 1, 0, 0]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_flt_radix(const int* radices, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = radices[i] == FLT_RADIX;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
