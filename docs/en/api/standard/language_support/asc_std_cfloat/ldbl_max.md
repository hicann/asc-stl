# LDBL_MAX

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

`LDBL_MAX` describes `long double` and gives its largest finite value. An operation that exceeds this range may overflow. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MAX` without parentheses. On 950PR the expression has type `long double`.

## Constraints

The comparison threshold comes from the target floating-point format. The example specifies the layout of the encoded input.

## Example

### SIMT programming: Mask infinite and NaN power encodings

Power blocks arrive as unsigned IEEE 754 encodings with the sign bit cleared. Nonnegative finite encodings increase with their value. Compare each magnitude with the largest finite encoding to emit a validity mask. This kernel accepts a target long double with the precision and exponent range of binary64. On the tested 950PR configuration, input `[0x0, 0x7feffffffffffffe, 0x7fefffffffffffff, 0x7ff0000000000000, 0x7ff0000000000001]` produces `[1, 1, 1, 0, 0]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_max(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_MAX);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = magnitude_bits[i] <= encoding;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
