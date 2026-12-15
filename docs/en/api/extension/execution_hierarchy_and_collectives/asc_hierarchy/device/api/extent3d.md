# `asc::extent3d`

## Product support

C++17 / C++20.

## Description

Describe a shape using three unsigned extents defaulting to one. Use try_count to check the element count for overflow.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
struct extent3d { unsigned int x = 1, y = 1, z = 1; /* comparisons and try_count */ };
```

## Constraints

Coordinates are zero-based and extents are element counts. Use extent3d::try_count when an extent product could overflow.

## Example

```cpp
#include <asc/hierarchy>

bool tile_fits(asc::extent3d tile, unsigned long long capacity)
{
    unsigned long long count;
    return tile.try_count(count) && count <= capacity;
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [Three-dimensional extents and coordinates](../dimensions.md)
- [extent3d::try_count](extent3d_try_count.md)

## Members

- [`operator==`](../../extent3d_operator_equal.md)
- [`operator!=`](../../extent3d_operator_not_equal.md)
- [`try_count`](extent3d_try_count.md)
- [`x`](../../extent3d_x.md)
- [`y`](../../extent3d_y.md)
- [`z`](../../extent3d_z.md)
