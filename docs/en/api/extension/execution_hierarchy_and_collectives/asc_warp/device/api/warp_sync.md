# `asc::warp_sync`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Synchronize active members selected by the mask. The parent participates in partitioning and the selected subgroup synchronizes.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
void warp_sync(lane_mask participants);
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `participants` | Mask or per-element condition selecting participants. |

## Return value

Returns void. The operation acts through its writable arguments or memory ordering.

## Constraints

`partition_active` returns the mask of participants with the same vote as the caller. `active_group()` returns the currently coalesced group. Both `partition_group` overloads return the caller’s subgroup. Use size() for its size and thread_rank() for the caller’s rank. `warp_sync` returns void and waits for selected active lanes.

`partition_active` filters the ballot result. `warp_sync` uses [coalesced_threads and binary_partition](https://asc.gitcode.com/guide/programming_guide/advanced_programming/simt_cooperative_groups.html) to select a subgroup of the currently active lanes. Only that subgroup executes `sync()`. CUDA’s `__syncwarp(mask)` can wait for other named lanes; 950 cannot bring lanes from another branch to this call. Full support requires future hardware.

## Example

```cpp
#include <asc/warp>

__global__ void exchange_tile(float* output)
{
    extern __ubuf__ float tile[];
    const unsigned lane = threadIdx.x;
    tile[lane] = output[blockIdx.x * 32 + lane];
    asc::warp_sync(asc::active_mask());
    output[blockIdx.x * 32 + lane] = tile[lane ^ 1];
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [Partition and synchronize warp lanes](../groups.md)
