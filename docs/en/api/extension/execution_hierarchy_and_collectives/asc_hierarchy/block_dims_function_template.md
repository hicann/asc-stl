# asc::block_dims (Function template)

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

`asc::block_dims` creates a 3D size description for the block level.

## Function Prototype

```cpp
namespace asc {
template<unsigned int X, unsigned int Y = 1, unsigned int Z = 1> constexpr asc::level_dimensions<asc::block_level> block_dims() noexcept;
} // namespace asc
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `X` | A compile-time value used by the selected prototype; the allowed range is bounded by the declaration and the constraints. |
| `Y` | A compile-time value used by the selected prototype; the allowed range is bounded by the declaration and the constraints. |
| `Z` | A compile-time value used by the selected prototype; the allowed range is bounded by the declaration and the constraints. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::level_dimensions<asc::block_level>` | Returns the execution hierarchy or launch dimensions composed of the current grid and thread block sizes. |

## Constraints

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

- [API list for this header](asc_hierarchy.md)
