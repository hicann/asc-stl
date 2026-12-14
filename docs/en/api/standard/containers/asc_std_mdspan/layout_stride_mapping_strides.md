# asc::std::layout_stride::mapping::strides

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

`asc::std::layout_stride::mapping::strides` returns the array of per-dimension strides.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

```cpp
asc::std::array<typename asc::std::layout_stride::mapping<Extents>::index_type, Extents::rank()> asc::std::layout_stride::mapping<Extents>::strides() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `As declared` | A copy of the array holding the stride of each dimension in dimension order. |

## Constraints

- The stride array is consistent with the number of dimensions and never throws.

## Example

One thread handles each tile. Each input gives the tile height. Width is three. Compute the physical element offset for logical coordinate (1,1). Use a row pitch of four. Inputs [2,3] yield [5, 5].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_layout_stride_mapping_strides(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    using Mapping = asc::std::layout_stride::mapping<Shape>;
    const Shape shape(input[row]);
    const asc::std::array<int, 2> strides{{4, 1}};
    const Mapping mapping(shape, strides);
    const auto pitch = mapping.strides();
    output[row] = pitch[0] + pitch[1];
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)
