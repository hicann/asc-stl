# `asc::std::operator<<`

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

Shifts the bits of `lhs` left by `shift` positions, filling the vacated positions with zeros. Returns the result as a new `byte`.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer> constexpr byte operator<<(byte lhs, Integer shift) noexcept;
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
| `lhs` | Input | The left operand of type `byte`. |
| `shift` | Input | The number of bits to shift left. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte` | Returns the `byte` value obtained by shifting the integer value of `lhs` left by `shift` bits. |

## Constraints

The count must be integral, at least zero, and smaller than the width of unsigned int. The operation shifts an unsigned int and converts the result back to byte.

## Example

### SIMT programming: Pack a pair of unsigned four-bit values

Each thread handles two consecutive quantized values in the range 0 to 15. The first value occupies the high four bits of the output byte and the second occupies the low four bits. Input `[10, 3, 0, 15]` gives `[0xa3, 0x0f]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `2 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void pack_uint4_pair(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte high{input[2 * i]};
    const asc::std::byte low{input[2 * i + 1]};
    output[i] = asc::std::to_integer<unsigned char>((high << 4) | low);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
