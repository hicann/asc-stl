# `asc::launch_dimensions`

## Product support

C++17 / C++20.

## Description

Hold the launch block shape in block and the grid shape in grid.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
struct launch_dimensions { extent3d block{}; extent3d grid{}; };
```

## Constraints

Coordinates are zero-based and extents are element counts. Use extent3d::try_count when an extent product could overflow.

## Example

```cpp
#include <asc/hierarchy>

asc::launch_dimensions image_launch(unsigned width, unsigned height)
{
    return {{16, 8, 1}, {width / 16 + (width % 16 != 0), height / 8 + (height % 8 != 0), 1}};
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [Three-dimensional extents and coordinates](../dimensions.md)

## Members

- [`block`](../../launch_dimensions_block.md)
- [`grid`](../../launch_dimensions_grid.md)
