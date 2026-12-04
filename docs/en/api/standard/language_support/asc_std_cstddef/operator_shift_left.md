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

One AI Core writes to `out`, a global buffer with room for at least 4 `int`. The left operand is a byte and the shift count is an int. The result 0xc0 contains the low eight bits after shifting left twice. The operator returns a new byte and leaves the original value at 240. Unsigned shift counts 0 and 8 show the boundaries of one byte. Zero leaves 129 unchanged. Eight is within the width of unsigned int, and converting the result back to an eight-bit byte gives zero. Expected output in order: `[192, 240, 129, 0]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_operator_shift_left(__gm__ int* out)
{
    s::byte value{0xf0};
    const s::byte result = (value << 2);
    out[0] = s::to_integer<int>(result);
    out[1] = s::to_integer<int>(value);
    s::byte edge{0x81};
    out[2] = s::to_integer<int>(edge << 0u);
    out[3] = s::to_integer<int>(edge << 8u);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
