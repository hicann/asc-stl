# asc::extent3d

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/hierarchy>`.

`asc::extent3d` holds the unsigned extents of the X, Y, and Z dimensions.

## Declaration

```cpp
namespace asc {
struct extent3d {
    unsigned int x, y, z;
    constexpr extent3d(unsigned int x_value = 1, unsigned int y_value = 1,
                       unsigned int z_value = 1) noexcept;
    constexpr unsigned long long count() const noexcept;
    constexpr bool operator==(extent3d other) const noexcept;
    constexpr bool operator!=(extent3d other) const noexcept;
};
}  // namespace asc
```

## Constraints

- With assertions enabled, `count()` checks that the product fits in `unsigned long long` before multiplying by the third dimension.
- The per-axis sizes must satisfy the legal launch limits of the current device, and x*y*z must be representable in unsigned long long; being non-zero alone is not sufficient to guarantee this condition. Value operations here do not validate actual hardware limits.

- Provides C++17 constexpr Host/Device hierarchy interfaces.
- Values with extents require every dimension to be non-zero.
- The total extent count is computed as x*y*z in unsigned 64-bit arithmetic.

## Example

Launch two blocks of 8 × 4 × 1 threads. Each thread scales one element from its block-sized tile.

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const asc::extent3d tile{8, 4, 1};
    const auto i = blockIdx.x * (tile.count()) + threadIdx.x + tile.x * (threadIdx.y + tile.y * threadIdx.z);
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**Expected result.** For inputs 0 through 59 and count 60, the output is 0, 2, …, 118. The last four threads skip the memory access.

## Related APIs

- [API list for this header](asc_hierarchy.md)
