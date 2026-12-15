# asc::extent3d::extent3d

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

`asc::extent3d::extent3d` initializes an `asc::extent3d` object with the parameters provided by the caller.

## Function Prototype

Member of: [`asc::extent3d`](extent3d.md).

```cpp
constexpr extent3d(unsigned int x = 1, unsigned int y = 1, unsigned int z = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | The number of elements in the x dimension (the 1st dimension), unsigned 32-bit, defaulting to 1; values with extents require this dimension to be non-zero. |
| `y` | Input | The number of elements in the y dimension (the 2nd dimension), unsigned 32-bit, defaulting to 1; values with extents require this dimension to be non-zero. |
| `z` | Input | The number of elements in the z dimension (the 3rd dimension), unsigned 32-bit, defaulting to 1; values with extents require this dimension to be non-zero. |

## Return Value

No return value.

## Constraints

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

- [`asc::extent3d`](extent3d.md)
- [API list for this header](asc_hierarchy.md)
