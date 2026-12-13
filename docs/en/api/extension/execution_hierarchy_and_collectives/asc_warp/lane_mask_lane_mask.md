# asc::lane_mask::lane_mask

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

`asc::lane_mask::lane_mask` initializes an `asc::lane_mask` object with the parameters provided by the caller.

## Function Prototype

Member of: [`asc::lane_mask`](lane_mask.md).

```cpp
constexpr explicit lane_mask(unsigned int value = 0) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Raw 32-bit lane mask value (unsigned int; the default 0 is the empty mask): bit i (counting from 0) set to 1 indicates that lane i belongs to the set. |

## Return Value

No return value.

## Constraints

- Construction, observation, and bitwise operations on mask values are available on Host, in AI Core SIMD programming, and in AI Core SIMT programming.
- Each bit corresponds to a lane numbered 0-31 in the warp; 1 indicates that the lane is selected.
- The mask value itself performs no synchronization; when using it in a warp operation, the participant rendezvous requirements of that operation must also be satisfied.

## Example

Each thread processes one 32-bit selection word and writes the resulting selection or comparison flag.

```cpp
#include <asc/warp>

__global__ void KeepLowLanes(const unsigned* flags, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    result[i] = (bits & asc::lane_mask{15u}).value();
}
```

**Expected result**　For flags[i] = 3, result[i] is 3.

## Related APIs

- [`asc::lane_mask`](lane_mask.md): A bit set of lanes in a warp; bit i corresponds to the lane numbered i.
