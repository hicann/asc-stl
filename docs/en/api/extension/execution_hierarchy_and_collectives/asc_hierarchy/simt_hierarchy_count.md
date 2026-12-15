# asc::simt_hierarchy::count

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

`asc::simt_hierarchy::count` returns the number of linear elements contained in the specified SIMT level.

## Function Prototype

Member of: [`asc::simt_hierarchy`](simt_hierarchy.md).

### Prototype 1

```cpp
constexpr unsigned long long count(asc::block_level) const noexcept;
```

### Prototype 2

```cpp
constexpr unsigned long long count(asc::grid_level) const noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Level tag (unnamed parameter) | Input | Level tag: pass asc::block (a block_level value) to select the block level; returns the total number of elements x*y*z of that level's 3D sizes. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Level tag (unnamed parameter) | Input | Level tag: pass asc::grid (a grid_level value) to select the grid level; returns the total number of elements x*y*z of that level's 3D sizes. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `unsigned long long` | Returns the unsigned 64-bit count x*y*z of the selected 3D extents; it does not return a size object. |
| Prototype 2 | `unsigned long long` | Returns the unsigned 64-bit count x*y*z of the selected 3D extents; it does not return a size object. |

## Constraints

- The per-axis sizes must satisfy the legal launch limits of the current device, and x*y*z must be representable in unsigned long long; being non-zero alone is not sufficient to guarantee this condition. Value operations here do not validate actual hardware limits.

- Provides C++17 constexpr Host/Device hierarchy interfaces.
- Values with extents require every dimension to be non-zero.
- The total extent count is computed as x*y*z in unsigned 64-bit arithmetic.

## Example

Launch two blocks of 32 × 1 × 1 threads. Each thread scales one element from its block-sized tile.

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const auto shape = asc::make_hierarchy(asc::grid_dims<2>(), asc::block_dims<32>());
    const auto i = blockIdx.x * (shape.count(asc::block)) + threadIdx.x;
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**Expected result.** For inputs 0 through 59 and count 60, the output is 0, 2, …, 118. The last four threads skip the memory access.

## Related APIs

- [`asc::simt_hierarchy`](simt_hierarchy.md)
- [API list for this header](asc_hierarchy.md)
