# `asc::warp_shuffle_up`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Read a lower-numbered source lane in the current segment.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_up(
    float value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_up(
    int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_up(
    unsigned int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_up(
    long long value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_up(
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

Compute adjacent differences within each warp-sized signal tile. The first sample in each tile has no predecessor and writes zero. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void TileDifference(const float* samples, float* differences, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = samples[i];
    const auto previous = asc::warp_shuffle_up(value, 1, asc::active_mask());
    differences[i] = previous.valid ? value - previous.data : 0.0f;
}
```

[Full operator context](../shuffle.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/shuffle.h)
- [Shuffle values within a warp](../shuffle.md)
