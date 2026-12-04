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

One AI Core writes to `out`, a global buffer with room for at least 1 `int`. Complementing the byte changes 00001111 to 11110000, which converts to the int value 240. Expected output in order: `[240]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_operator_bit_not(__gm__ int* out)
{
    const s::byte value{0x0f};
    out[0] = s::to_integer<int>(~value);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
