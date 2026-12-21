# asc::remainder_by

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

Returns the remainder by subtracting the product of the quotient and the stored divisor from value.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class UInt> UInt remainder_by(UInt value, const fixed_divisor<UInt>& divisor) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `UInt` | Unsigned standard integer type, for example `unsigned`. |
| `value` | Dividend of the same `UInt` type as the divisor object. |
| `divisor` | Read-only reference to an object constructed with a positive divisor. |

## Return Value

Returns the remainder, from zero to the original divisor minus one as `UInt`.

## Constraints

Call in a 950 SIMT thread. UInt must be a standard unsigned integer type and the divisor must be positive.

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
