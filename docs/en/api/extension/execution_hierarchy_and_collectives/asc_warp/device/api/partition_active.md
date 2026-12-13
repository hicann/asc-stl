# `asc::partition_active`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Return a mask of active participants with the same predicate value as the caller.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
lane_mask partition_active(bool predicate, lane_mask participants) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `predicate` | Condition selecting an element or thread. Register predicates take a whole vector and an active mask. |
| `participants` | Mask or per-element condition selecting participants. |

## Return value

Return a mask of active participants with the same predicate value as the caller.

## Constraints

`partition_active` returns the mask of participants with the same vote as the caller. `active_group()` returns the currently coalesced group. Both `partition_group` overloads return the caller’s subgroup. Use size() for its size and thread_rank() for the caller’s rank. `warp_sync` returns void and waits for selected active lanes.

All parent lanes reach the partition together. Valid tile sizes are 1, 2, 4, 8, 16 and 32. In `partition_active`, inactive bits in the participants mask are excluded from both partitions.

`partition_active` filters the ballot result. `warp_sync` uses [coalesced_threads and binary_partition](https://asc.gitcode.com/guide/programming_guide/advanced_programming/simt_cooperative_groups.html) to select a subgroup of the currently active lanes. Only that subgroup executes `sync()`. CUDA’s `__syncwarp(mask)` can wait for other named lanes; 950 cannot bring lanes from another branch to this call. Full support requires future hardware.

## Example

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

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [Partition and synchronize warp lanes](../groups.md)
