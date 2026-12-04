# asc::std::bit_width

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

Header: `<asc/std/bit>`.

`asc::std::bit_width` returns the number of significant bits required to represent the unsigned input.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int bit_width(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer value to be measured; returns the number of significant bits of its representation (returns 0 when the value is 0). |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns the number of significant bits required to represent the unsigned input. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

One AI Core writes to `out`, a global buffer with room for at least 3 `int`. The input is an 8-bit unsigned char. The result counts bits needed to represent the value. Binary 1000 needs four bits. Expected output in order: `[0, 1, 4]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_bit_width(__gm__ int* out)
{
    out[0] = s::bit_width(static_cast<unsigned char>(0));
    out[1] = s::bit_width(static_cast<unsigned char>(1));
    out[2] = s::bit_width(static_cast<unsigned char>(8));
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)

[Complete usage example](../../../../../../examples/standard/bit_flags/README_en.md).
