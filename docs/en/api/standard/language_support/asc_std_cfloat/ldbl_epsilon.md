# LDBL_EPSILON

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

`LDBL_EPSILON` describes `long double` and gives the gap between one and the next representable value above one. Adjacent values at other magnitudes may have different spacing. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_EPSILON` without parentheses. On 950PR the expression has type `long double`.

## Constraints

The comparison threshold comes from the target floating-point format. The example specifies the layout of the encoded input.

## Example

### SIMT programming: Test calibration residuals at unit scale

The input contains finite nonnegative, normalized residuals encoded as IEEE 754 words. Compare them with the gap from one to the next representable value and emit a convergence mask. The comparison is specific to unit scale. This kernel accepts a target long double with the precision and exponent range of binary64. On the tested 950PR configuration, input `[0x0, 0x3cafffffffffffff, 0x3cb0000000000000, 0x3cb0000000000001, 0x10000000000000]` produces `[1, 1, 1, 0, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_epsilon(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_EPSILON);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = magnitude_bits[i] <= encoding;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
