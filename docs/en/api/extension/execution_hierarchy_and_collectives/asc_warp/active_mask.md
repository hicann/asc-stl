# asc::active_mask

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

`asc::active_mask` returns the mask of lanes that are active in the current warp.

## Function Prototype

```cpp
namespace asc {
asc::lane_mask active_mask() noexcept;
} // namespace asc
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `asc::lane_mask` | Returns the mask of lanes that are active in the current warp. |

## Constraints

- Can only be called in AI Core SIMT programming.
- All participating active threads must call it in converged control flow.

## Example

Write one bitmap of valid input positions per warp. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void StoreTileMask(unsigned* active_bits, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto active = asc::active_mask();
    if (threadIdx.x == 0) {
        active_bits[blockIdx.x] = active.value();
    }
}
```

**Expected result**　For n = 35, the two blocks write 0xffffffff and 0x7.

## Related APIs

- [`asc::lane_mask`](lane_mask.md): A bit set of lanes in a warp; bit i corresponds to the lane numbered i.
