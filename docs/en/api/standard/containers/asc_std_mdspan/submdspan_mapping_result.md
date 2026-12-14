# asc::std::submdspan_mapping_result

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

`asc::std::submdspan_mapping_result` produces a non-owning subview of an existing multidimensional view, or the corresponding mapping, from slice specifications.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Declaration

```cpp
namespace asc::std {
template<class Mapping> struct submdspan_mapping_result;
} // namespace asc::std
```

## Constraints

- All valid combinations of integer rank-reducing/full/pair-like/strided slices, zero and any rank, static/dynamic/mixed/empty extents, layout_left/layout_right/layout_stride sources, and standard-layout preservation or layout_stride fallback.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain pointer domain.

## Example

One thread handles each tile. Each tile has a 2×3 logical shape with a physical row pitch of four ints. The trailing 99 or 88 is padding and must not contribute. Sum the two entries in the final column. Inputs [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] yield [9, 90].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_submdspan_mapping_result(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, 2, 3>;
    using View = asc::std::mdspan<const int, Shape, asc::std::layout_stride>;
    const asc::std::array<int, 2> strides{{4, 1}};
    const View::mapping_type pitch(Shape{}, strides);
    const View tile(input + 8 * row, pitch);
    using Result = decltype(asc::std::submdspan_mapping(pitch, asc::std::full_extent, 2));
    const Result column = asc::std::submdspan_mapping(pitch, asc::std::full_extent, 2);
    const int* first = tile.data_handle() + column.offset;
    output[row] = first[column.mapping(0)] + first[column.mapping(1)];
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)
