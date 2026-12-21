# asc::dot_accumulate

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

Adds a packed dot product to initial. Bits=8 uses four byte pairs. Bits=16 pairs two halfwords of a with the low or high two bytes of b selected by High. Packed determines component signedness and the sum wraps to 32 bits.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<unsigned Bits, bool High, class Packed, class Acc>
Acc dot_accumulate(Packed a, Packed b, Acc initial) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `Bits` | 8 or 16, the width of each component taken from `a`. |
| `High` | For 16-bit components, false selects the low two bytes of `b` and true the high two. Both settings use all four bytes for 8-bit components. |
| `Packed`, `a`, `b` | Two packed 32-bit operands. `Packed` determines the signedness of their components. |
| `Acc`, `initial` | 32-bit integer accumulator type and its initial value. |

## Return Value

Returns the low 32 bits of `initial` plus the sum of component products, interpreted as `Acc`.

## Constraints

Call in a 950 SIMT thread. Packed and Acc must both be 32-bit integers.

## Example

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::dot_accumulate<8, false>(0x01020304u, 0x01010101u, 0u);
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
