# asc::warp_any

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

Each active lane supplies its own boolean to `asc::warp_any` at the call site. Every participating lane receives the same result.

## Function Prototype

```cpp
namespace asc {
bool warp_any(bool predicate) noexcept;
}  // namespace asc
```

## Parameters

`predicate` is the boolean supplied by this lane. For example, `lane == 0` makes only lane zero vote true.

## Return Value

True when at least one active lane votes true.

## Constraints

Call this function from a SIMT kernel. Lanes of the same warp that execute this call vote synchronously and receive the same result. Inside a branch, only lanes that take the branch vote.

The 950 primitive [asc_any](https://asc.gitcode.com/api/SIMT-API/Warp_functions/Warp_vote_functions/asc_any.html) accepts only the predicate. CUDA’s `__any_sync(mask, predicate)` also accepts a participation mask. Explicit participation masks remain unsupported pending hardware support.

## Example

Write one flag per warp that contains a sample above the threshold. Use a one-dimensional launch with 32 threads per block and one block per group of up to 32 elements.

```cpp
#include <asc/warp>

__global__ void MarkThresholdHits(const float* input, unsigned* hit_flags, unsigned n, float threshold)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto result = asc::warp_any(input[i] > threshold);
    if (threadIdx.x == 0) {
        hit_flags[blockIdx.x] = result;
    }
}
```

**Expected result**　For {-1, 4, 1} and a threshold of 2, hit_flags[0] is 1.

## Related APIs

- [Voting in a partial warp](device/mask.md)
- [API list for this header](asc_warp.md)
