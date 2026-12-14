# `asc::std::operator>>=`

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

Shifts the bits of `lhs` right by `shift` positions, filling the vacated positions with zeros. Stores the result in `lhs`.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer> constexpr byte& operator>>=(byte& lhs, Integer shift) noexcept;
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
| `shift` | Input | The number of bits to shift right. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte&` | A reference to the updated `lhs`. |

## Constraints

The count must be integral, at least zero, and smaller than the width of unsigned int. The operation shifts an unsigned int and converts the result back to byte.

## Example

### SIMT programming: Unpack four two-bit labels into contiguous positions

Each thread decodes one packed byte starting at its two lowest bits. After each label it shifts the remaining labels down with `>>=`. The output has `4 × count` bytes, four consecutive positions per input byte. Input `0x63` gives `[3, 0, 2, 1]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `4 × count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void unpack_four_labels(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte packed{input[i]};
    for (unsigned col = 0; col < 4; ++col) {
        output[4 * i + col] = asc::std::to_integer<unsigned char>(packed & asc::std::byte{3});
        packed >>= 2u;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
