# `asc::block_extents`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Return the thread counts along x, y and z in the current block.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
extent3d block_extents() noexcept;
```

## Parameters

None.

## Return value

Return the thread counts along x, y and z in the current block.

## Constraints

Query inside the current SIMT launch. The x coordinate varies fastest in linear ranks. The query performs no synchronization.

## Example

```cpp
#include <asc/hierarchy>

__global__ void add_image_bias(const float* src, float* dst, unsigned width, unsigned height, float bias)
{
    const asc::index3d tile = asc::block_index_3d();
    const auto block = asc::block_extents();
    const auto grid = asc::grid_extents();
    const auto local = asc::thread_index_3d();
    if (tile.z != 0 || local.z != 0) return;
    const unsigned x = tile.x * block.x + local.x;
    for (unsigned y = tile.y * block.y + local.y; x < width && y < height; y += grid.y * block.y) {
        const auto i = static_cast<unsigned long long>(y) * width + x;
        dst[i] = src[i] + bias;
    }
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT threads, blocks, warps and subgroups](../threads.md)
