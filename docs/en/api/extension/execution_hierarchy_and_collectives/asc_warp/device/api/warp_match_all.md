# `asc::warp_match_all`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Test whether the selected lanes hold the same value.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
bool warp_match_all(bool value, lane_mask selected) noexcept;

bool warp_match_all(float value, lane_mask selected) noexcept;

bool warp_match_all(int value, lane_mask selected) noexcept;

bool warp_match_all(unsigned int value, lane_mask selected) noexcept;

bool warp_match_all(long long value, lane_mask selected) noexcept;

bool warp_match_all(unsigned long long value, lane_mask selected) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `value` | Value at this position or scalar to broadcast or convert. |
| `selected` | Mask or per-element condition selecting participants. |

## Return value

True when the caller is selected and every selected lane is active and matches its value. An empty selection yields false. Floating-point matching is bitwise.

## Constraints

`warp_match_any` returns the selected active lanes matching this lane, or an empty mask if the caller is unselected. `warp_match_all` is true only for a selected caller when the mask is nonempty and every selected lane is active and matches. `warp_reduce_add`, `warp_reduce_min` and `warp_reduce_max` return the sum, minimum and maximum of all active lanes respectively. Each caller receives the same result, of the input type.

All callers supply the same `selected`. The underlying `asc_shfl` has no participation mask. Matching compares selected active lanes; `warp_match_all` returns false if any selected lane is absent. The three reductions include all current active lanes and return the result to each. CUDA’s integer `__reduce_*_sync` takes a participation mask, while CUB WarpReduce guarantees the result only in the first lane.

## Example

```cpp
#include <asc/warp>

__global__ void uniform_labels(const unsigned* labels, unsigned* uniform)
{
    const auto i = blockIdx.x * 32 + threadIdx.x;
    const bool same = asc::warp_match_all(labels[i], asc::active_mask());
    if (threadIdx.x == 0) uniform[blockIdx.x] = same;
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/collectives.h)
- [Warp matching and reductions](../match.md)
