# Three-dimensional extents and coordinates

## Product support

Ascend 950PR and 950DT.

## Description

The default extent is (1,1,1) and the default coordinate is (0,0,0). Equality compares the three individual axes.

## Declaration

```cpp
namespace asc {
struct extent3d {
    unsigned int x = 1, y = 1, z = 1;
    constexpr bool operator==(extent3d other) const noexcept;
    constexpr bool operator!=(extent3d other) const noexcept;
    constexpr bool try_count(unsigned long long& output) const noexcept;
};
struct index3d {
    unsigned int x = 0, y = 0, z = 0;
    constexpr bool operator==(index3d other) const noexcept;
    constexpr bool operator!=(index3d other) const noexcept;
};
struct launch_dimensions { extent3d block{}; extent3d grid{}; };
inline constexpr unsigned int warp_size = 32;
}  // namespace asc
```

## Usage constraints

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

**Expected result.** For shape {3,2,1}, bias 1 and input 0 through 5, the output is 1 through 6. A zero extent results in no memory accesses.

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`extent3d`](api/extent3d.md)
- [`index3d`](api/index3d.md)
- [`launch_dimensions`](api/launch_dimensions.md)
- [`warp_size`](../warp_size.md)
