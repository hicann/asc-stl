# asc::lane_mask::`operator>>=`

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

Header: `<asc/warp>`.

`asc::lane_mask::operator>>=` shifts the current lane mask right by the specified number of positions.

## Function Prototype

Member of: [`asc::lane_mask`](lane_mask.md).

```cpp
constexpr asc::lane_mask& operator>>=(int shift) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `shift` | Input | Number of positions to shift right (0~31): this object's mask is shifted right bit by bit (high bits filled with 0) and written back to itself. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::lane_mask&` | Returns a reference to the object; the referenced object must remain valid while the reference is in use. |

## Constraints

- shift must be within [0, 31]; negative shifts or shifts of 32 or greater are not valid calls.

- Construction, observation, and bitwise operations on mask values are available on Host, in AI Core SIMD programming, and in AI Core SIMT programming.
- Each bit corresponds to a lane numbered 0-31 in the warp; 1 indicates that the lane is selected.
- shift must be within [0, 31]; this value operation performs no warp rendezvous or memory synchronization.

## Example

Each thread processes one 32-bit selection word and writes the resulting selection or comparison flag.

```cpp
#include <asc/warp>

__global__ void ShiftToPredecessors(const unsigned* flags, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    bits >>= 1;
    result[i] = bits.value();
}
```

**Expected result**　For flags[i] = 3, result[i] is 1.

## Related APIs

- [`asc::lane_mask`](lane_mask.md): A bit set of lanes in a warp; bit i corresponds to the lane numbered i.
