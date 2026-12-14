# LDBL_HAS_SUBNORM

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

`LDBL_HAS_SUBNORM` indicates whether the `long double` format supports positive subnormal values below its smallest positive normal. The values 1, 0 and −1 mean supported, absent and indeterminate. This property of the format does not specify how each device instruction handles subnormal inputs. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_HAS_SUBNORM` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Identify subnormal lookup-table entries

Inputs are finite IEEE 754 encodings with the sign bit cleared. When the format advertises subnormal support, flag positive encodings below the smallest normal. This import mask operates on the stored payload. This kernel accepts a target long double with the precision and exponent range of binary64. On the tested 950PR configuration, input `[0x0, 0x1, 0xfffffffffffff, 0x10000000000000, 0x10000000000001]` produces `[0, 1, 1, 0, 0]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_has_subnorm(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_MIN);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = LDBL_HAS_SUBNORM == 1 && magnitude_bits[i] > 0 && magnitude_bits[i] < encoding;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
