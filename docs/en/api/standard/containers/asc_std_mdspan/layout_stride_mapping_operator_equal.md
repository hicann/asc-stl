# asc::std::layout_stride::mapping::`operator==`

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

`asc::std::layout_stride::mapping::operator==` determines whether two strided mappings are equivalent: the number of dimensions, the per-dimension extents, and the strides are all equal, and the offset of the other mapping at the all-zero subscript is 0.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: `layout_stride`::`mapping`<`Extents`>. The following is a declaration summary of the hidden friend, omitting implementation parameters used only for participation selection; it is called with operator syntax.

### Prototype 1

```cpp
template<class OtherMapping>
friend constexpr bool operator==(const mapping& left, const OtherMapping& right) noexcept;
```

### Prototype 2

```cpp
template<class OtherMapping>
friend constexpr bool operator==(const OtherMapping& left, const mapping& right) noexcept;
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `OtherMapping` | The other mapping type; it must satisfy the layout mapping conditions below. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left layout mapping; its dimensions and the applicable stride information are compared. |
| `right` | Input | The right layout mapping; no underlying elements are read. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the two mappings are equivalent. |

## Constraints

- `OtherMapping` must satisfy the layout mapping requirements, have the same rank, and have `is_always_strided()` equal to true. The explicit swapped-direction form is provided only for C++17, and `OtherMapping` must not be a `layout_stride` mapping itself.
- Compares the dimensions and the corresponding layout information; it does not access or compare underlying elements.

## Example

One thread handles each tile. A cached mapping describes two rows of three channels. Compare the incoming tile height to determine whether the mapping can be reused. Inputs [2,1] yield [1, 0].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_layout_stride_mapping_operator_equal(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    using Mapping = asc::std::layout_stride::mapping<Shape>;
    const Shape original(2), incoming(input[row]);
    const asc::std::array<int, 2> pitch{{4, 1}};
    const Mapping first(original, pitch), second(incoming, pitch);
    output[row] = first == second;
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)
