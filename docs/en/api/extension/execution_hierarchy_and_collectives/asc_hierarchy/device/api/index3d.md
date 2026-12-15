# `asc::index3d`

## Product support

C++17 / C++20.

## Description

Store three coordinates x, y and z, each defaulting to zero.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
struct index3d { unsigned int x = 0, y = 0, z = 0; /* comparison operators */ };
```

## Constraints

Coordinates are zero-based and extents are element counts. Use extent3d::try_count when an extent product could overflow.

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

## Members

- [`operator==`](index3d_operator_equal.md)
- [`operator!=`](index3d_operator_not_equal.md)
- [`x`](index3d_x.md)
- [`y`](index3d_y.md)
- [`z`](index3d_z.md)
