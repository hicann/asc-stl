# Minimum-width integer limit macros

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

These macros give the actual limits of the minimum-width integer aliases. N specifies the minimum width. The selected target types determine their bounds.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INT_LEAST8_MIN`, `INT_LEAST8_MAX`, `UINT_LEAST8_MAX`, `INT_LEAST16_MIN`, `INT_LEAST16_MAX`, `UINT_LEAST16_MAX`, `INT_LEAST32_MIN`, `INT_LEAST32_MAX`, `UINT_LEAST32_MAX`, `INT_LEAST64_MIN`, `INT_LEAST64_MAX`, `UINT_LEAST64_MAX`

## Constraints

Each group provides the signed minimum, signed maximum and unsigned maximum. The unsigned minimum is zero and has no separate UINT…_MIN macro.

## Example

The kernel writes 12 integers to `out` in global memory. Outputs are grouped by widths 8, 16, 32 and 64. Each triple compares the signed lower bound, signed upper bound and unsigned upper bound with numeric_limits of the matching type. Expected output is `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_least_width_limits(__gm__ int* out)
{
    out[0] = INT_LEAST8_MIN == s::numeric_limits<s::int_least8_t>::lowest();
    out[1] = INT_LEAST8_MAX == s::numeric_limits<s::int_least8_t>::max();
    out[2] = UINT_LEAST8_MAX == s::numeric_limits<s::uint_least8_t>::max();
    out[3] = INT_LEAST16_MIN == s::numeric_limits<s::int_least16_t>::lowest();
    out[4] = INT_LEAST16_MAX == s::numeric_limits<s::int_least16_t>::max();
    out[5] = UINT_LEAST16_MAX == s::numeric_limits<s::uint_least16_t>::max();
    out[6] = INT_LEAST32_MIN == s::numeric_limits<s::int_least32_t>::lowest();
    out[7] = INT_LEAST32_MAX == s::numeric_limits<s::int_least32_t>::max();
    out[8] = UINT_LEAST32_MAX == s::numeric_limits<s::uint_least32_t>::max();
    out[9] = INT_LEAST64_MIN == s::numeric_limits<s::int_least64_t>::lowest();
    out[10] = INT_LEAST64_MAX == s::numeric_limits<s::int_least64_t>::max();
    out[11] = UINT_LEAST64_MAX == s::numeric_limits<s::uint_least64_t>::max();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
