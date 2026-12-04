# asc::std::countr_zero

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

`asc::std::countr_zero` counts the number of consecutive zero bits starting from the least significant bit.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int countr_zero(T value) noexcept;
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type of the input. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer being queried; returns the number of binary digits of `T` when it is 0. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | The number of consecutive zero bits from the least significant end, or the width of T for zero. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`. Check for zero before using the result as a bit index.

## Example

One AI Core writes to `out`, a global buffer with room for at least 3 `int`. The input is an 8-bit unsigned char. Count consecutive zeros from the least significant end. Decimal 40 is 00101000, ending in three zeros. Expected output in order: `[8, 3, 0]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_countr_zero(__gm__ int* out)
{
    out[0] = s::countr_zero(static_cast<unsigned char>(0));
    out[1] = s::countr_zero(static_cast<unsigned char>(40));
    out[2] = s::countr_zero(static_cast<unsigned char>(1));
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
