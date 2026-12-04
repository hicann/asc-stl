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

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. The template argument selects the integer result type. Converting the same 8-bit byte to unsigned char and int yields 255 in both cases. Expected output in order: `[255, 255]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_to_integer(__gm__ int* out)
{
    s::byte value{0xff};
    out[0] = s::to_integer<unsigned char>(value);
    out[1] = s::to_integer<int>(value);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
