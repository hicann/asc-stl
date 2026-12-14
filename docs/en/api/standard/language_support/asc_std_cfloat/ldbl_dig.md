# LDBL_DIG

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

For `long double`, `LDBL_DIG` gives the number of significant decimal digits guaranteed to survive conversion from decimal to this type and back within its normal range with correct rounding. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Validate decimal precision before importing quantization parameters

For each parameter, validate the requested significant-digit count before converting its decimal value to long double. For values in range, up to LDBL_DIG decimal digits survive the round trip through the floating-point format. On the tested 950PR configuration, input `[0, 14, 15, 16]` produces `[0, 1, 1, 0]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_dig(const int* significant_digits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = significant_digits[i] >= 1 && significant_digits[i] <= LDBL_DIG;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
