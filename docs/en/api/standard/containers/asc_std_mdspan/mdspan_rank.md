# asc::std::mdspan::rank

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

`asc::std::mdspan::rank` returns the total number of dimensions.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`asc::std::mdspan`](mdspan.md).

```cpp
// Excerpt of the declaration inside the asc::std::mdspan class; template parameters and other members are provided by the owning class.
static constexpr rank_type rank() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `rank_type` | Returns the total number of dimensions. |

## Constraints

- This query is provided starting from C++17; for the element access forms and language conditions, see [`mdspan`](mdspan.md#constraints).

- A static query that returns `extents_type::rank()`, that is, the number of dimensions; it requires no view construction or access to underlying elements.

## Example

One thread handles each tile. Each tile has a 2×3 logical shape with a physical row pitch of four ints. The trailing 99 or 88 is padding and must not contribute. Report the logical element count, excluding row padding. Inputs [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] yield [6, 6].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_mdspan_rank(const int* input, int* output, unsigned count)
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
    int n = 1;
    for (View::rank_type dim = 0; dim < tile.rank(); ++dim) {
        n *= tile.extent(dim);
    }
    output[row] = n;
}
```

## Related APIs

- [`asc::std::mdspan`](mdspan.md)
- [API list for this header](asc_std_mdspan.md)
