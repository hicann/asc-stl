# asc::std::layout_right::mapping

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

`layout_right::mapping<Extents>` maps multidimensional indices to linear storage offsets in a layout where the rightmost dimension is contiguous.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Declaration

Member of: [`asc::std::layout_right`](layout_right.md).

```cpp
// Excerpt of the declaration inside the asc::std::layout_right class; template parameters and other members are provided by the owning class.
template<class Extents> class mapping;
```

## Constraints

- `required_span_size()` returns the product of the extents. A rank-zero mapping returns 1.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain pointer domain.

## Example

One thread handles each tile. Each input gives the tile height. Width is three. Compute the physical element offset for logical coordinate (1,1). Use row-major layout. Inputs [2,3] yield [4, 4].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_layout_right_mapping(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    using Mapping = asc::std::layout_right::mapping<Shape>;
    const Shape shape(input[row]);
    const Mapping mapping(shape);
    output[row] = mapping(1, 1);
}
```

## Related APIs

- [`asc::std::layout_right`](layout_right.md)
- [API list for this header](asc_std_mdspan.md)
