# asc::std::extents::static_extent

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

`asc::std::extents::static_extent` returns the compile-time static extent of the specified dimension.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`asc::std::extents`](extents.md).

```cpp
// Excerpt of the declaration inside the asc::std::extents class; template parameters and other members are provided by the owning class.
static constexpr size_t static_extent(rank_type index) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | The number of the dimension whose static extent is to be queried, starting from 0; it must be smaller than the total number of dimensions (`rank()`), and `dynamic_extent` is returned when that dimension is dynamic. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the compile-time static extent of the specified dimension. |

## Constraints

- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

One thread handles each tile. Each input is the actual height of a tensor tile of width three. Construct the shape and report its element count, including zero-height tiles. Inputs [2,0,3] yield [6, 0, 9].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_extents_static_extent(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    const int height = input[row];
    Shape shape(height);
    static_assert(Shape::static_extent(0) == asc::std::dynamic_extent);
    output[row] = shape.extent(0) * Shape::static_extent(1);
}
```

## Related APIs

- [`asc::std::extents`](extents.md)
- [API list for this header](asc_std_mdspan.md)
