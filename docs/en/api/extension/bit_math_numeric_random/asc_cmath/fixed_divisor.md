# asc::fixed_divisor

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

Stores a positive unsigned divisor and a precomputed reciprocal for repeated quotient and remainder queries.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Declaration

```cpp
template<class UInt> class fixed_divisor;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `UInt` | Unsigned standard integer type, for example `unsigned`. |

## Type

[Construct the object](fixed_divisor_fixed_divisor.md) with a positive divisor and pass it to `divide_by` or `remainder_by`.

## Constraints

Call in a 950 SIMT thread. UInt must be a standard unsigned integer type and the divisor must be positive.

Construction requires a nonzero divisor. Define `asc_stl_lib_enable_device_assertions` to check it on device.

## Example

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    asc::fixed_divisor<unsigned> divisor(7);
    out[threadIdx.x] = asc::divide_by(30u, divisor);
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
