# asc::std::operator^=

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

Set each result bit when the two input bits differ and store the result in the left operand.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Function Prototype

```cpp
namespace asc::std {
constexpr byte& operator^=(byte& lhs, byte rhs) noexcept;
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

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. Both operands are bytes. The result 0xc3 contains bits set in exactly one input. Compound assignment modifies value and returns a reference to that object. Expected output in order: `[195, 1]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_operator_bit_xor_assign(__gm__ int* out)
{
    s::byte value{0xf0};
    const s::byte mask{0x33};
    s::byte& result = (value ^= mask);
    out[0] = s::to_integer<int>(result);
    out[1] = &result == &value;
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
