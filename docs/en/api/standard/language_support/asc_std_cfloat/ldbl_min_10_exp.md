# LDBL_MIN_10_EXP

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

For `long double`, `LDBL_MIN_10_EXP` gives the smallest integer e for which 10 raised to e is in the normal range. This is a base-10 exponent. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MIN_10_EXP` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Check the lower normal scaling exponent

Each channel descriptor encodes the power of ten as an integer exponent. Each thread sets one validity mask element for the lower normal exponent. The descriptor producer validates the opposite end of the range. On the tested 950PR configuration, input `[-308, -307, -306]` produces `[0, 1, 1]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_min_10_exp(const int* scale_exponent, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = scale_exponent[i] >= LDBL_MIN_10_EXP;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
