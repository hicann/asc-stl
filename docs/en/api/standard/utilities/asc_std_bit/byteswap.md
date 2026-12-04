# asc::std::byteswap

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

`asc::std::byteswap` rearranges the object representation of an integer in reverse byte order.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer> [[nodiscard]] constexpr Integer byteswap(Integer value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Integer` | Integer type (signed or unsigned). |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The integer value to be rearranged in reverse byte order; only the byte order of the object representation is rearranged, and the bit values are unchanged. |

## Return Value

| Return type | Description |
| --- | --- |
| `Integer` | Returns the integer value after its bytes are reversed. |

## Constraints

Integer may be a signed or unsigned integral type other than bool. Byte reversal is independent of native endianness. A one-byte value is unchanged.

## Example

One AI Core writes to `out`, a global buffer with room for at least 5 `int`. On this target unsigned short has two bytes, so 0x1234 becomes 0x3412. An unsigned char occupies one byte and retains its value. The next two calls reverse all bytes of 32- and 64-bit unsigned inputs. The last call checks the same 16-bit pattern using a signed short. Expected output in order: `[1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_byteswap(__gm__ int* out)
{
    out[0] = s::byteswap(static_cast<unsigned short>(0x1234)) == 0x3412;
    out[1] = s::byteswap(static_cast<unsigned char>(0xa5)) == 0xa5;
    out[2] = s::byteswap(0x01020304u) == 0x04030201u;
    out[3] = s::byteswap(0x0102030405060708ULL) == 0x0807060504030201ULL;
    out[4] = s::byteswap(static_cast<short>(0x1234)) == 0x3412;
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
