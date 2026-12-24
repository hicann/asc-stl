# asc::fixed_divisor::fixed_divisor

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

Saves divisor and computes the reciprocal at construction. Division by one takes a dedicated path.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class UInt>
class fixed_divisor {
public:
    explicit fixed_divisor(UInt divisor) noexcept;
};
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `UInt` | Unsigned standard integer type, for example `unsigned`. |
| `divisor` | Positive input divisor fixed at construction. |

## Return Value

Initializes the current object for repeated divisions by the same value.

## Constraints

Call in a 950 SIMT thread. UInt must be a standard unsigned integer type and the divisor must be positive.

Construction requires a nonzero divisor. Define `asc_stl_lib_enable_device_assertions` to check it on device.

## Example

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    asc::fixed_divisor<unsigned> divisor(7);
    out[threadIdx.x] = asc::remainder_by(30u, divisor);
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
