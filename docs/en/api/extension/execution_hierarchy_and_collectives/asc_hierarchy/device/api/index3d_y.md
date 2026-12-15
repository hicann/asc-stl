# `asc::index3d::y`

## Product support

C++17 / C++20.

## Description

Zero-based coordinate along the y axis.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
unsigned int y = 0;
```

## Constraints

try_count writes x × y × z and returns true when the product fits in unsigned long long. A zero extent produces zero. On overflow it returns false and preserves the output argument.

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

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [Three-dimensional extents and coordinates](../dimensions.md)
