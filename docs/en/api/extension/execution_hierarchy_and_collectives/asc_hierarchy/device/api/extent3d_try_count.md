# `asc::extent3d::try_count`

## Product support

C++17 / C++20.

## Description

Write x × y × z to output and return true when representable as unsigned long long. On overflow return false and leave output unchanged.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
constexpr bool try_count(unsigned long long& output) const noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `output` | Output object receiving the result. |

## Return value

Write x × y × z to output and return true when representable as unsigned long long. On overflow return false and leave output unchanged.

## Constraints

try_count writes x × y × z and returns true when the product fits in unsigned long long. A zero extent produces zero. On overflow it returns false and preserves the output argument.

## Example

Apply a bias to a flat array with the given three-dimensional shape. Each thread handles a grid-stride slice.

```cpp
#include <asc/hierarchy>

__global__ void add_bias(const float* input, float* output, asc::extent3d shape, float bias)
{
    unsigned long long count;
    if (!shape.try_count(count)) {
        return;
    }
    for (auto i = asc::grid_thread_rank(); i < count; i += asc::grid_thread_count()) {
        output[i] = input[i] + bias;
    }
}
```

[Full operator context](../dimensions.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [Three-dimensional extents and coordinates](../dimensions.md)
