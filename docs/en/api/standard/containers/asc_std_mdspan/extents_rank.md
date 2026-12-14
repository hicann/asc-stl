# asc::std::extents::rank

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

Header: `<asc/std/mdspan>`.

`asc::std::extents::rank` returns the total number of dimensions.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`asc::std::extents`](extents.md).

```cpp
// Excerpt of the declaration inside the asc::std::extents class; template parameters and other members are provided by the owning class.
static constexpr rank_type rank() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `rank_type` | Returns the total number of dimensions. |

## Constraints

- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

One thread handles each tile. Each input is the actual height of a tensor tile of width three. Construct the shape and report its element count, including zero-height tiles. Inputs [2,0,3] yield [6, 0, 9].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_extents_rank(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    const int height = input[row];
    Shape shape(height);
    int elements = 1;
    for (Shape::rank_type axis = 0; axis < Shape::rank(); ++axis) {
        elements *= shape.extent(axis);
    }
    output[row] = static_cast<int>(elements);
}
```

## Related APIs

- [`asc::std::extents`](extents.md)
- [API list for this header](asc_std_mdspan.md)
