# `asc::index3d::operator==`

## Product support

C++17 / C++20.

## Description

Test whether all three coordinates are equal.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
constexpr bool operator==(index3d other) const noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `other` | Other object to compare. |

## Return value

Test whether all three coordinates are equal.

## Constraints

Coordinates are zero-based and extents are element counts. Use extent3d::try_count when an extent product could overflow.

## Example

```cpp
#include <asc/hierarchy>

__global__ void record_tile(const float* src, float* output, asc::index3d selected)
{
    const auto block = asc::block_index_3d();
    if (block == selected && asc::thread_index() == 0)
        output[asc::block_index()] = src[asc::block_index()];
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [Three-dimensional extents and coordinates](../dimensions.md)
