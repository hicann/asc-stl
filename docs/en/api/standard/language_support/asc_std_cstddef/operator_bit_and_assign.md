# asc::std::operator&=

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

Set each result bit only when both input bits are one and store the result in the left operand.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
constexpr byte& operator&=(byte& lhs, byte rhs) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `lhs` | Input/Output | The writable `byte` that receives the result. |
| `rhs` | Input | The right operand of type `byte`. |

## Return Value

| Return type | Description |
| --- | --- |
| `byte&` | A reference to the updated `lhs`. |

## Constraints

Compound assignment requires a modifiable byte lvalue on the left and returns a byte& to that object.

## Example

### SIMT programming: Clear padding bits at the end of each row

Each row packs five pixels into the five low bits of a byte. One thread handles one row. It clears the three padding bits of its local byte with `&=` and stores the result. Input `[0xff, 0x2a, 0x00]` gives `[0x1f, 0x0a, 0x00]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void trim_mask_tail(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte row{input[i]};
    row &= asc::std::byte{0x1f};
    output[i] = asc::std::to_integer<unsigned char>(row);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
