# asc::warp_ballot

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

`asc::warp_ballot` returns the mask of active lanes whose predicate is true in the current warp.

## Function Prototype

```cpp
namespace asc {
asc::lane_mask warp_ballot(bool predicate) noexcept;
}  // namespace asc
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `predicate` | Input | The boolean vote cast by this lane. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::lane_mask` | Bit i is set when lane i participates and votes true. All other bits are zero. |

## Constraints

Call this function from a SIMT kernel. Lanes of the same warp that execute this call vote synchronously and receive the same result. Inside a branch, only lanes that take the branch vote.

The 950 primitive [asc_ballot](https://asc.gitcode.com/api/SIMT-API/Warp_functions/Warp_vote_functions/asc_ballot.html) accepts only the predicate. CUDA’s `__ballot_sync(mask, predicate)` also accepts a participation mask. Explicit participation masks remain unsupported pending hardware support.

## Example

Pack each sample’s threshold decision into one bit and write one 32-bit word per warp. Use a one-dimensional launch with 32 threads per block and one block per group of up to 32 elements.

```cpp
#include <asc/warp>

__global__ void PackThresholdBits(const float* input, unsigned* hit_bits, unsigned n, float threshold)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto result = asc::warp_ballot(input[i] > threshold).value();
    if (threadIdx.x == 0) {
        hit_bits[blockIdx.x] = result;
    }
}
```

**Expected result**　For {3, -1, 4, 0} and a threshold of 2, hit_bits[0] is 0x5.

## Related APIs

- [Voting in a partial warp](device/mask.md)
- [`asc::lane_mask`](lane_mask.md)
