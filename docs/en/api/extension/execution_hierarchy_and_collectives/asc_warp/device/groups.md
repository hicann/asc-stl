# Partition and synchronize warp lanes

## Product Support

Ascend 950PR and 950DT series.

## Description

Partition a group by a per-lane condition or wait for selected lanes.

## Declarations

```cpp
namespace asc {
lane_mask partition_active(bool predicate, lane_mask participants) noexcept;
[[nodiscard]] ::cooperative_groups::coalesced_group active_group() noexcept;
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::coalesced_group& parent, bool predicate) noexcept;
template <unsigned Size, class Parent>
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::thread_block_tile<Size, Parent>& parent, bool predicate) noexcept;
void warp_sync(lane_mask participants);
}  // namespace asc
```

## Parameters

`predicate` is this lane’s boolean. `participants` marks lanes to include. The first partition_group overload accepts a coalesced parent group. The second takes a thread_block_tile, whose Size is its lane count and Parent is its parent group type.

## Return Value

`partition_active` returns the mask of participants with the same vote as the caller. `active_group()` returns the currently coalesced group. Both `partition_group` overloads return the caller’s subgroup. Use size() for its size and thread_rank() for the caller’s rank. `warp_sync` returns void and waits for selected active lanes.

## Constraints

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

**Expected result**　Input {-3, 2, -1, 7} produces {2, 7, -3, -1}.

## Count peers in an active group or a fixed tile

Launch 32 threads per block. The first kernel supports a tail by forming an active group inside the bounds check. The second takes full blocks and splits each into two 16-thread tiles before partitioning by sign. Each writes the size of the calling lane’s subgroup to sizes[i]. For a full block of positive values, the kernels write 32 and 16 respectively.

```cpp
#include <asc/warp>
#include <simt_api/cooperative_groups.h>

__global__ void count_active_sign(const float* samples, unsigned* sizes, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < n) {
        auto parent = asc::active_group();
        auto peers = asc::partition_group(parent, samples[i] >= 0.0f);
        sizes[i] = peers.size();
    }
}

__global__ void count_tile_sign(const float* samples, unsigned* sizes)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    auto parent = cooperative_groups::tiled_partition<16>(cooperative_groups::this_thread_block());
    auto peers = asc::partition_group(parent, samples[i] >= 0.0f);
    sizes[i] = peers.size();
}
```

## Related APIs

- [Warp operations](../device_apis.md)

## Individual API reference

- [`active_group`](api/active_group.md)
- [`partition_active`](api/partition_active.md)
- [`partition_group`](api/partition_group.md)
- [`warp_sync`](api/warp_sync.md)
