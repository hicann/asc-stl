# `asc::std::operator<<=`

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

Header: `<asc/std/cstddef>`.

Shifts the bits of `lhs` left by `shift` positions, filling the vacated positions with zeros. Stores the result in `lhs`.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer> constexpr byte& operator<<=(byte& lhs, Integer shift) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Integer` | The integer type of the shift count. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `lhs` | Input/Output | The writable `byte` that receives the result. |
| `shift` | Input | The number of bits to shift left. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte&` | A reference to the updated `lhs`. |

## Constraints

The count must be integral, at least zero, and smaller than the width of unsigned int. The operation shifts an unsigned int and converts the result back to byte.

## Example

### SIMT programming: Pack four two-bit labels in column order

Each thread reads a group of four adjacent labels in the range 0 to 3. Before inserting a label it shifts the partially packed byte left by two. Input `[1, 2, 0, 3]` forms the bit pattern `01 10 00 11` and gives `0x63`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `4 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void pack_four_labels(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte packed{};
    for (unsigned col = 0; col < 4; ++col) {
        packed <<= 2u;
        packed |= asc::std::byte{input[4 * i + col]};
    }
    output[i] = asc::std::to_integer<unsigned char>(packed);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
