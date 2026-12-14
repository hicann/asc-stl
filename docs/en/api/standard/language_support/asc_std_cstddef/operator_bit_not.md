# asc::std::operator~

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

Invert each bit, returning a new asc::std::byte.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
constexpr byte operator~(byte value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The byte value to be bitwise negated; each bit of its underlying unsigned char is inverted. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte` | Invert each bit. |

## Constraints

Use asc::std::byte operands and call to_integer to read the result as an integer.

## Example

### SIMT programming: Derive a background mask from a foreground mask

Each thread reads one foreground mask byte covering eight valid pixels. Complementing its bits marks the background pixels with 1. Input `[0x00, 0x35, 0xff]` gives `[0xff, 0xca, 0x00]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void invert_binary_mask(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte foreground{input[i]};
    output[i] = asc::std::to_integer<unsigned char>(~foreground);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
