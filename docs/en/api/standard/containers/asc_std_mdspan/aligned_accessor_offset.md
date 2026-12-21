# asc::std::aligned_accessor::offset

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

`asc::std::aligned_accessor::offset` moves the underlying data handle according to the mapping result.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`asc::std::aligned_accessor`](aligned_accessor.md).

```cpp
// Excerpt of the declaration inside the asc::std::aligned_accessor class; template parameters and other members are provided by the owning class.
constexpr typename offset_policy::data_handle_type offset(data_handle_type pointer, size_t index) const noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | The element data handle to be advanced; it must satisfy the alignment requirement of the accessor. |
| `index` | Input | The number of elements to advance, a non-negative value; the result is pointer + index. |

## Return Value

| Return type | Description |
| --- | --- |
| `typename offset_policy::data_handle_type` | Returns the underlying storage offset that the given multidimensional index maps to. |

## Constraints

- With Host library assertions enabled, a nonzero offset requires a non-null pointer. The result must be within the same array or one past its end.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain pointer domain.

## Example

One thread handles each tile. Each input row holds four integer features. Extract the third channel into a sparse feature stream. Align the input base to 16 bytes. Each row also spans 16 bytes. Apply the offset policy after shifting to the second element.  Inputs [10,20,30,40], [50,60,70,80] yield [30, 70].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_aligned_accessor_offset(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Features = asc::std::aligned_accessor<const int, 16>;
    Features access;
    const int* first = input + 4 * row;
    auto tail = access.offset(first, 1);
    Features::offset_policy shifted;
    output[row] = shifted.access(tail, 1);
}
```

## Related APIs

- [`asc::std::aligned_accessor`](aligned_accessor.md)
- [API list for this header](asc_std_mdspan.md)
