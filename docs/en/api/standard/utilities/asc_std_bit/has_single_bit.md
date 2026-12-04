# asc::std::has_single_bit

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

`asc::std::has_single_bit` determines whether an unsigned value has exactly one set bit.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr bool has_single_bit(T value) noexcept;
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
| `value` | Input | The unsigned integer value to be checked; determines whether it has exactly one binary bit set to 1 (that is, a power of two). |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | True exactly when one bit is set. Zero gives false. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

One AI Core writes to `out`, a global buffer with room for at least 3 `int`. The input is an 8-bit unsigned char. The predicate is true only for exactly one set bit. Zero has none, 8 has one, and 9 has two. Expected output in order: `[0, 1, 0]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_has_single_bit(__gm__ int* out)
{
    out[0] = s::has_single_bit(static_cast<unsigned char>(0));
    out[1] = s::has_single_bit(static_cast<unsigned char>(8));
    out[2] = s::has_single_bit(static_cast<unsigned char>(9));
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)

[Complete usage example](../../../../../../examples/standard/bit_flags/README_en.md).
