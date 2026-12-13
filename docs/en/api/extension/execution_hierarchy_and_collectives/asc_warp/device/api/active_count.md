# `asc::active_count`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Count the set lane bits in group.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
unsigned active_count(lane_mask group) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `group` | Thread group or membership mask being queried or partitioned. |

## Return value

Count the set lane bits in group.

## Constraints

The function inspects the supplied bits. Intersect group with active_mask() first to count only currently active lanes.

## Example

### Example use

Stably partition each block into nonnegative and negative samples using separate input and output buffers. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void PartitionSamples(const float* input, float* output, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = input[i];
    const bool keep = value >= 0.0f;
    const auto positives = asc::warp_ballot(keep);
    const auto peers = asc::partition_active(keep, asc::active_mask());
    const auto position = asc::active_rank(peers) + (keep ? 0u : asc::active_count(positives));
    output[i - threadIdx.x + position] = value;
}
```

[Full operator context](../groups.md)

### Example use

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

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/lane_mask.h)
- [Lane masks, active threads and voting](../mask.md)
