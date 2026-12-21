# asc::std::mdspan::stride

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

`asc::std::mdspan::stride` returns the stride between adjacent elements of the specified dimension.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`mdspan`](mdspan.md). This query is not declared `noexcept`.

```cpp
constexpr index_type stride(rank_type rank_index) const;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `rank_index` | Input | The number of the dimension whose stride is to be queried, starting from 0; it must satisfy `rank_index` < `rank()`, and the number of elements by which adjacent elements of that dimension are separated is returned. |

## Return Value

| Return type | Description |
| --- | --- |
| `index_type` | Returns the stride between adjacent elements of the specified dimension. |

## Constraints

- Only dimensions satisfying `r < rank()` have strides. A rank-zero scalar has no valid dimension index.
- This query is provided starting from C++17; for the element access forms and language conditions, see [`mdspan`](mdspan.md#constraints).

- `rank_index` must be smaller than `rank()`; the mapping must support the stride query, and the result must be representable by `index_type`.

## Example

One thread handles each tile. Each tile has a 2×3 logical shape with a physical row pitch of four ints. The trailing 99 or 88 is padding and must not contribute. Sum the two entries in the final column. Inputs [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] yield [9, 90].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_mdspan_stride(const int* input, int* output, unsigned count)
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
    const auto channel = tile.extent(1) - 1;
    const auto* base = tile.data_handle() + channel * tile.stride(1);
    output[row] = base[0] + base[tile.stride(0)];
}
```

## Related APIs

- [`asc::std::mdspan`](mdspan.md)
- [API list for this header](asc_std_mdspan.md)
