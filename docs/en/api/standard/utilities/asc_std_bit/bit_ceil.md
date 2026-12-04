# asc::std::bit_ceil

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

`asc::std::bit_ceil` returns the smallest power of two not less than the input.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_ceil(T value) noexcept;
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
| `value` | Input | The unsigned integer to be rounded up to a power of two; returns the smallest power of two not less than it. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | Returns the smallest power of two not less than the input. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`. The rounded result must fit the input type. For an eight-bit unsigned char the largest valid input is 128.

## Example

One AI Core writes to `out`, a global buffer with room for at least 5 `int`. The input is an 8-bit unsigned char. Round up to a power of two. Zero gives 1, an exact power is preserved, and 9 gives 16. The rounded value must be representable. For an 8-bit unsigned char, 127 rounds up to 128, and 128 is itself valid. The next power of two for 129 is unrepresentable. Expected output in order: `[1, 8, 16, 128, 128]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_bit_ceil(__gm__ int* out)
{
    out[0] = s::bit_ceil(static_cast<unsigned char>(0));
    out[1] = s::bit_ceil(static_cast<unsigned char>(8));
    out[2] = s::bit_ceil(static_cast<unsigned char>(9));
    out[3] = s::bit_ceil(static_cast<unsigned char>(127));
    out[4] = s::bit_ceil(static_cast<unsigned char>(128));
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
