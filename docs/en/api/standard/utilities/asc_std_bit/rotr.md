# asc::std::rotr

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

`asc::std::rotr` rotates an unsigned value right by the int argument count. Negative counts rotate in the opposite direction.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T rotr(const T value, const int count) noexcept;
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
| `value` | Input | The unsigned integer value to be rotated right; the shifted-out low bits wrap around into the high bits. |
| `count` | Input | The number of bits to rotate right; it takes effect modulo the bit width of `T` and may be a value not less than the bit width. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | The rotated unsigned value. The effective count is taken modulo the bit width of T and shifted-out bits re-enter at the other end. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

One AI Core writes to `out`, a global buffer with room for at least 3 `int`. The input is the 8-bit pattern 10000001 and the count is an int. Positive counts rotate right with wraparound. A negative count reverses direction, and a full eight positions restores 129. Expected output in order: `[192, 3, 129]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_rotr(__gm__ int* out)
{
    const unsigned char bits = 0x81;
    out[0] = s::rotr(bits, 1);
    out[1] = s::rotr(bits, -1);
    out[2] = s::rotr(bits, 8);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
