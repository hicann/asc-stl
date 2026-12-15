# `asc::subgroup_count`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Return the number of subgroups in the parent, group.meta_group_size().

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class Group>
unsigned subgroup_count(const Group& group) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `group` | Thread group or membership mask being queried or partitioned. |

## Return value

Return the number of subgroups in the parent, group.meta_group_size().

## Constraints

Query a group that provides meta_group_size() or meta_group_rank(). Subgroup numbering starts at zero.

## Example

Launch a one-dimensional grid of 32-thread blocks. Each block holds two successive groups of 16 samples and adds bias[0] or bias[1] to the respective group. Form both groups before checking the tail. The group index selects the bias and tile.thread_rank() gives the lane within that group. With 35 samples, only three threads write in block two.

```cpp
#include <asc/hierarchy>
#include <simt_api/cooperative_groups.h>

__global__ void add_channel_bias(const float* input, const float* bias, float* output, unsigned count)
{
    auto tile = cooperative_groups::tiled_partition<16>(cooperative_groups::this_thread_block());
    const auto channel = asc::subgroup_index(tile);
    const auto base = asc::block_index() * asc::subgroup_count(tile) * 16;
    const auto i = base + channel * 16 + tile.thread_rank();
    if (i < count) output[i] = input[i] + bias[channel];
}
```

[Full operator context](../threads.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT threads, blocks, warps and subgroups](../threads.md)
