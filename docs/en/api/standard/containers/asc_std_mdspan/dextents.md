# asc::std::dextents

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

`asc::std::dextents` constructs a runtime dimension-length type with the specified number of dimensions.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Declaration

dextents is an alias of `extents` in which every dimension is `dynamic_extent`. The following queries the resulting type with a public template; dynamic_shape_type is only an example name, not another public interface.

```cpp
template<class IndexType, asc::std::size_t Rank>
using dynamic_shape_type = asc::std::dextents<IndexType, Rank>;
```

## Constraints

- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

One thread handles each tile. Each input is the actual height of a tensor tile of width three. Construct the shape and report its element count, including zero-height tiles. Inputs [2,0,3] yield [6, 0, 9].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_dextents(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::dextents<int, 2>;
    Shape shape(input[row], 3);
    output[row] = static_cast<int>(shape.extent(0) * shape.extent(1));
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)
