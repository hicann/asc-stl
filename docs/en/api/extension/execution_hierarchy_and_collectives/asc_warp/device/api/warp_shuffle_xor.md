# `asc::warp_shuffle_xor`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Read the source lane obtained by XORing the lane index with the argument.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_xor(
    float value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_xor(
    int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_xor(
    unsigned int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_xor(
    long long value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_xor(
    unsigned long long value, int lane, lane_mask selected) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `value` | Value at this position or scalar to broadcast or convert. |
| `lane` | Source index, relative distance or XOR mask for the selected shuffle, or the register lane to broadcast. |
| `selected` | Mask or per-element condition selecting participants. |

## Return value

Return {data, valid}. Validity requires active, selected source and destination lanes and an in-segment source. Otherwise data holds the caller’s input.

## Constraints

Participating threads in the warp must execute the same call site.

## Example

Use 32 threads per block and four adjacent lanes per channel group. idx broadcasts the first channel’s 64-bit record ID. down reads the successor and xor exchanges adjacent even and odd channels. Check validity for partial groups. Values [2,5,4,9] give forward differences [3,-1,5,0] and paired values [5,2,9,4].

```cpp
#include <asc/warp>

__global__ void channel_neighbors(const float* x, const unsigned long long* ids,
    float* difference, float* paired, unsigned long long* reference, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) return;
    const auto active = asc::active_mask();
    const auto leader = asc::warp_shuffle_idx<4>(ids[i], 0, active);
    const auto next = asc::warp_shuffle_down<4>(x[i], 1, active);
    const auto partner = asc::warp_shuffle_xor<4>(x[i], 1, active);
    reference[i] = leader.data;
    difference[i] = next.valid ? next.data - x[i] : 0.0f;
    paired[i] = partner.data;
}
```

[Full operator context](../shuffle.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/shuffle.h)
- [Shuffle values within a warp](../shuffle.md)
