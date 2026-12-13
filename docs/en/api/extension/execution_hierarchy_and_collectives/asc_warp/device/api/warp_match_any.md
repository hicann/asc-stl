# `asc::warp_match_any`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Return a mask of selected lanes matching the calling lane's value.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
lane_mask warp_match_any(bool value, lane_mask selected) noexcept;

lane_mask warp_match_any(float value, lane_mask selected) noexcept;

lane_mask warp_match_any(int value, lane_mask selected) noexcept;

lane_mask warp_match_any(unsigned int value, lane_mask selected) noexcept;

lane_mask warp_match_any(long long value, lane_mask selected) noexcept;

lane_mask warp_match_any(unsigned long long value, lane_mask selected) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `value` | Value at this position or scalar to broadcast or convert. |
| `selected` | Mask or per-element condition selecting participants. |

## Return value

Return the mask of selected active lanes matching the caller. An unselected caller receives an empty mask.

## Constraints

`warp_match_any` returns the selected active lanes matching this lane, or an empty mask if the caller is unselected. `warp_match_all` is true only for a selected caller when the mask is nonempty and every selected lane is active and matches. `warp_reduce_add`, `warp_reduce_min` and `warp_reduce_max` return the sum, minimum and maximum of all active lanes respectively. Each caller receives the same result, of the input type.

## Example

For each label, write its frequency within the current warp. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void LabelFrequency(const unsigned* labels, unsigned* counts, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto peers = asc::warp_match_any(labels[i], asc::active_mask());
    counts[i] = asc::active_count(peers);
}
```

[Full operator context](../match.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/collectives.h)
- [Warp matching and reductions](../match.md)
