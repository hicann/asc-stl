# asc::std::dynamic_extent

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

Header: `<asc/std/mdspan>`, `<asc/std/span>`.

`asc::std::dynamic_extent` marks the dimension in a multidimensional structure whose length is determined at runtime.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Declaration

This constant is exposed by <asc/std/`span`> and <asc/std/`mdspan`> and is used as the template marker for a dynamic length.

```cpp
namespace asc::std {
inline constexpr size_t dynamic_extent = static_cast<size_t>(-1);
}
```

## Constraints

- Supports fixed or dynamic extents, as well as pointers, arrays, and compatible contiguous ranges.
- In AI Core SIMD programming, it can be used only when the element pointer or range is representable as a standard plain pointer; no non-standard GM/UB pointer overloads are provided.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

One thread handles each tile. Each input is the actual height of a tensor tile of width three. Construct the shape and report its element count, including zero-height tiles. Inputs [2,0,3] yield [6, 0, 9].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_dynamic_extent(const int* input, int* output, unsigned count)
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

- [API list for this header](asc_std_mdspan.md)
