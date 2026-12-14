# LDBL_MANT_DIG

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

For `long double`, `LDBL_MANT_DIG` gives the number of radix digits in the significand, including its most significant digit. With radix 2 these digits are bits. Querying the target compiler’s format constant requires no runtime arithmetic in this floating-point type.

## Declaration

Use `LDBL_MANT_DIG` without parentheses. On 950PR the expression has type `int`.

## Constraints

The value depends on the floating-point format of the target.

## Example

### SIMT programming: Choose channels with exactly representable counters

Each descriptor gives the bit width of a nonnegative counter. For a binary format, every integer of that width converts exactly to long double when it uses at most LDBL_MANT_DIG bits. Emit a mask for the normalization stage. On the tested 950PR configuration, input `[0, 52, 53, 54]` produces `[0, 1, 1, 0]`.

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_mant_dig(const int* counter_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = FLT_RADIX == 2 && counter_bits[i] >= 1 && counter_bits[i] <= LDBL_MANT_DIG;
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
