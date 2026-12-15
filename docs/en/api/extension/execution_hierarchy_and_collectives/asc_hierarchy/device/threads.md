# SIMT threads, blocks, warps and subgroups

## Product support

Ascend 950PR and 950DT.

## Description

Coordinates flatten in x, y, z order with x changing fastest. The grid-wide rank and thread count determine the first index and stride of a grid-stride loop.

## Declaration

```cpp
namespace asc {
index3d thread_index_3d() noexcept;
index3d block_index_3d() noexcept;
extent3d block_extents() noexcept;
extent3d grid_extents() noexcept;
unsigned long long thread_index() noexcept;
unsigned long long block_index() noexcept;
unsigned long long thread_count() noexcept;
unsigned long long block_count() noexcept;
asc::std::uint64_t grid_thread_count() noexcept;
asc::std::uint64_t grid_thread_rank() noexcept;
unsigned int lane_id() noexcept;
unsigned int warp_index() noexcept;
unsigned int warp_count() noexcept;
template <class Group>
unsigned subgroup_count(const Group& group) noexcept;
template <class Group>
unsigned subgroup_index(const Group& group) noexcept;
}  // namespace asc
```

## Parameters and return values

| Query | Meaning |
| --- | --- |
| `thread_index_3d()`, `block_index_3d()` | Thread coordinates within a block or block coordinates within the grid, returned as `index3d`. |
| `block_extents()`, `grid_extents()` | An `extent3d` in threads per block dimension or blocks per grid dimension. |
| `thread_index()`, `block_index()` | Flatten the corresponding coordinates as `(z * size_y + y) * size_x + x`. |
| `grid_thread_rank()`, `grid_thread_count()` | Grid-stride start is `block_index() * thread_count() + thread_index()`. Stride is `block_count() * thread_count()`. |
| `lane_id()`, `warp_index()`, `warp_count()` | Remainder and quotient of the block-local rank divided by 32, and the number of warps rounded up. |
| `subgroup_index(group)`, `subgroup_count(group)` | Index of the cooperative subgroup in its parent and number of peer groups. Use `group.thread_rank()` for a thread’s index inside the subgroup. |

## Usage constraints

Coordinate queries return index3d, extent queries return extent3d. Each warp covers up to 32 consecutive threads in a block. Subgroup queries take a cooperative group and return its rank or the number of peer groups.

## Example

Launch two blocks of 8 × 4 threads. Each thread advances by the total number of threads until it reaches the end of the input.

```cpp
#include <asc/hierarchy>

__global__ void scale(const float* input, float* output, unsigned count, float factor)
{
    const auto stride = asc::grid_thread_count();
    for (auto i = asc::grid_thread_rank(); i < count; i += stride) {
        output[i] = input[i] * factor;
    }
}
```

**Expected result.** With input 0 through 69 and factor 2, the output is 0, 2, …, 138. The first six threads process two elements each.

## Apply a channel bias per cooperative tile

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

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`block_count`](../block_count.md)
- [`block_extents`](api/block_extents.md)
- [`block_index`](../block_index.md)
- [`block_index_3d`](api/block_index_3d.md)
- [`grid_extents`](api/grid_extents.md)
- [`grid_thread_count`](api/grid_thread_count.md)
- [`grid_thread_rank`](api/grid_thread_rank.md)
- [`lane_id`](../lane_id.md)
- [`subgroup_count`](api/subgroup_count.md)
- [`subgroup_index`](api/subgroup_index.md)
- [`thread_count`](../thread_count.md)
- [`thread_index`](../thread_index.md)
- [`thread_index_3d`](api/thread_index_3d.md)
- [`warp_count`](../warp_count.md)
- [`warp_index`](../warp_index.md)
