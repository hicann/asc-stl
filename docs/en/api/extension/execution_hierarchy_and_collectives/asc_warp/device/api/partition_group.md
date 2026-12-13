# `asc::partition_group`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Partition the parent by predicate and return the subgroup containing the caller.

Header `<asc/warp>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::coalesced_group& parent, bool predicate) noexcept;

template <unsigned Size, class Parent>
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::thread_block_tile<Size, Parent>& parent, bool predicate) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `parent` | Thread group or membership mask being queried or partitioned. |
| `predicate` | Condition selecting an element or thread. Register predicates take a whole vector and an active mask. |

## Return value

Partition the parent by predicate and return the subgroup containing the caller.

## Constraints

`partition_active` returns the mask of participants with the same vote as the caller. `active_group()` returns the currently coalesced group. Both `partition_group` overloads return the caller’s subgroup. Use size() for its size and thread_rank() for the caller’s rank. `warp_sync` returns void and waits for selected active lanes.

## Example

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

[Full operator context](../groups.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [Partition and synchronize warp lanes](../groups.md)
