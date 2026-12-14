# LDBL_DECIMAL_DIG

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

For `long double`, `LDBL_DECIMAL_DIG` gives the number of significant decimal digits sufficient to write a finite value of this type as decimal text and read it back as the original value. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_DECIMAL_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Check calibration export precision

Each thread checks the significant digits configured for one decimal calibration record. At least LDBL_DECIMAL_DIG digits are sufficient for round-tripping every finite long double value through correctly rounded text conversion. On the tested 950PR configuration, input `[-1, 16, 17, 19]` produces `[0, 0, 1, 1]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_decimal_dig(const int* export_precision, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = export_precision[i] >= LDBL_DECIMAL_DIG;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
