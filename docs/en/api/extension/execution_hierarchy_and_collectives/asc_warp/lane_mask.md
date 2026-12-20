# asc::lane_mask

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

A 32-bit mask identifies a set of lanes in a warp. Bit i selects lane i. For example, 0b0101 selects lanes 0 and 2.

## Declaration

```cpp
namespace asc {
class lane_mask;
} // namespace asc
```

## Constraints

- The shift count for `<<`, `>>`, `<<=` and `>>=` must be in `[0, 31]`. Assertions check this range before shifting.
- Construction, observation, and bitwise operations on mask values are available on Host, in AI Core SIMD programming, and in AI Core SIMT programming.
- Each bit corresponds to a lane numbered 0-31 in the warp; 1 indicates that the lane is selected.
- The mask value itself performs no synchronization; when using it in a warp operation, the participant rendezvous requirements of that operation must also be satisfied.

## Example

```cpp
#include <asc/warp>

__global__ void example(unsigned int* output)
{
    const unsigned int lane = asc::lane_id();
    const asc::lane_mask mask = asc::lane_mask::this_lane();
    output[lane] = mask.value() == (1U << lane);
}
```

**Expected result**　With one block of 32 threads, each output element is 1.

## Related APIs

- [Vote outcomes and kernel examples](device/mask.md)
- [API list for this header](asc_warp.md)
