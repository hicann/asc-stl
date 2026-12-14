# asc::std::operator| (byte overload) (function)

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

Set each result bit when either input bit is one, returning a new asc::std::byte.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
constexpr byte operator|(byte lhs, byte rhs) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `lhs` | Input | The left operand of type `byte`. |
| `rhs` | Input | The right operand of type `byte`. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte` | Set each result bit when either input bit is one. |

## Constraints

Use asc::std::byte operands and call to_integer to read the result as an integer.

## Example

### SIMT programming: Merge activation masks from two branches

Two branches produce packed activation masks. Each interleaved pair of bytes describes the same eight channels. A thread takes the union of the pair so that channels active in either branch appear in the output. Input `[0x05, 0x0c, 0x80, 0x01]` gives `[0x0d, 0x81]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `2 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void merge_activation_masks(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte first{input[2 * i]};
    const asc::std::byte second{input[2 * i + 1]};
    output[i] = asc::std::to_integer<unsigned char>(first | second);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
