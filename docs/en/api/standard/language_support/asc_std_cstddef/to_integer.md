# asc::std::to_integer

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

`asc::std::to_integer` converts a asc::std::byte to the specified integer type.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer> constexpr Integer to_integer(byte value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Integer` | The integer type to convert to. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The byte value to convert; returns the result of converting its underlying unsigned char value to Integer. |

## Return Value

| Return type | Description |
| --- | --- |
| `Integer` | Returns the value of the specified integer type represented by the current `byte`. |

## Constraints

Specify an integral destination type. Conversion to bool yields false for zero and true for a nonzero byte.

## Example

### SIMT programming: Convert pixel bytes to integer intensities

Each thread reads an unsigned grayscale byte, requests an `unsigned` result from `to_integer`, and multiplies by 257 to map the interval 0–255 to 0–65535. Widening before multiplication preserves the high bits. Input `[0, 128, 255]` gives `[0, 32896, 65535]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void scale_byte_intensity(const unsigned char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte sample{input[i]};
    const unsigned intensity = asc::std::to_integer<unsigned>(sample);
    output[i] = 257u * intensity;
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
