# Integer constant macros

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

Include `<asc/std/cstdint>`.

`INTN_C` and `UINTN_C` (where N is 8, 16, 32, or 64) form an integer constant expression whose type matches the promoted least-width integer type. INTMAX_C and UINTMAX_C use the maximum-width types. A narrow unsigned type can promote to int.

## Declaration

Each function-like macro takes an unsuffixed integer literal representable in the corresponding type, for example INT16_C(0x1234).

`INT8_C`, `UINT8_C`, `INT16_C`, `UINT16_C`, `INT32_C`, `UINT32_C`, `INT64_C`, `UINT64_C`, `INTMAX_C`, `UINTMAX_C`

## Constraints

Pass a single unsuffixed integer literal. For a negative value put unary minus outside the invocation, for example `-INT32_C(7)`.

## Example

The kernel writes 10 integers to `out` in global memory. Each output checks both the literal value and its expression type. Unary plus on a zero of the corresponding alias supplies its promoted type. The outputs are ordered by 8, 16, 32, 64, MAX, with signed first in each pair. Expected output is `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_integer_constant_macros(__gm__ int* out)
{
    out[0] = INT8_C(0x7f) == 0x7f &&
        s::is_same_v<decltype(INT8_C(0x7f)), decltype(+s::int_least8_t{})>;
    out[1] = UINT8_C(0xff) == 0xff &&
        s::is_same_v<decltype(UINT8_C(0xff)), decltype(+s::uint_least8_t{})>;
    out[2] = INT16_C(0x1234) == 0x1234 &&
        s::is_same_v<decltype(INT16_C(0x1234)), decltype(+s::int_least16_t{})>;
    out[3] = UINT16_C(0x1234) == 0x1234 &&
        s::is_same_v<decltype(UINT16_C(0x1234)), decltype(+s::uint_least16_t{})>;
    out[4] = INT32_C(0x12345678) == 0x12345678 &&
        s::is_same_v<decltype(INT32_C(0x12345678)), decltype(+s::int_least32_t{})>;
    out[5] = UINT32_C(0x12345678) == 0x12345678 &&
        s::is_same_v<decltype(UINT32_C(0x12345678)), decltype(+s::uint_least32_t{})>;
    out[6] = INT64_C(0x100000001) == 0x100000001 &&
        s::is_same_v<decltype(INT64_C(0x100000001)), decltype(+s::int_least64_t{})>;
    out[7] = UINT64_C(0x100000001) == 0x100000001 &&
        s::is_same_v<decltype(UINT64_C(0x100000001)), decltype(+s::uint_least64_t{})>;
    out[8] = INTMAX_C(0x123456789) == 0x123456789 &&
        s::is_same_v<decltype(INTMAX_C(0x123456789)), decltype(+s::intmax_t{})>;
    out[9] = UINTMAX_C(0x123456789) == 0x123456789 &&
        s::is_same_v<decltype(UINTMAX_C(0x123456789)), decltype(+s::uintmax_t{})>;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
