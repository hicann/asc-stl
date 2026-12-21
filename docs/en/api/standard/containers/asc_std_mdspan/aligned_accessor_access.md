# asc::std::aligned_accessor::access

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

`asc::std::aligned_accessor::access` obtains, through the accessor, a reference to the element at the given index.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

Member of: [`asc::std::aligned_accessor`](aligned_accessor.md).

```cpp
// Excerpt of the declaration inside the asc::std::aligned_accessor class; template parameters and other members are provided by the owning class.
constexpr reference access(data_handle_type pointer, size_t index) const noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Data handle pointing to the storage of the element to be accessed; it must satisfy the alignment requirement of the accessor (aligned to byte_alignment). |
| `index` | Input | Element subscript relative to pointer, starting from 0; returns a reference to the element at *(pointer + index). |

## Return Value

| Return type | Description |
| --- | --- |
| `reference` | Returns the element reference or access result corresponding to the given multidimensional index. |

## Constraints

- The pointer must allow access to the indexed element. Host library assertions diagnose null pointers. The caller must ensure that storage is sufficient.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain pointer domain.

## Example

One thread handles each tile. Each input row holds four integer features. Extract the third channel into a sparse feature stream. Align the input base to 16 bytes. Each row also spans 16 bytes.  Inputs [10,20,30,40], [50,60,70,80] yield [30, 70].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_aligned_accessor_access(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Features = asc::std::aligned_accessor<const int, 16>;
    Features access;
    const int* first = input + 4 * row;
    output[row] = access.access(first, 2);
}
```

## Related APIs

- [`asc::std::aligned_accessor`](aligned_accessor.md)
- [API list for this header](asc_std_mdspan.md)
