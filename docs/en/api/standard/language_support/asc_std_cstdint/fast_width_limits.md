# Fast integer limit macros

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

These macros describe the ranges of the fast integer aliases. When the implementation selects a wider type, its maximum can exceed the maximum of an exactly N-bit type.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INT_FAST8_MIN`, `INT_FAST8_MAX`, `UINT_FAST8_MAX`, `INT_FAST16_MIN`, `INT_FAST16_MAX`, `UINT_FAST16_MAX`, `INT_FAST32_MIN`, `INT_FAST32_MAX`, `UINT_FAST32_MAX`, `INT_FAST64_MIN`, `INT_FAST64_MAX`, `UINT_FAST64_MAX`

## Constraints

Each group provides the signed minimum, signed maximum and unsigned maximum. The unsigned minimum is zero and has no separate UINT…_MIN macro.

## Example

The kernel writes 12 integers to `out` in global memory. Outputs are grouped by widths 8, 16, 32 and 64. Each triple compares the signed lower bound, signed upper bound and unsigned upper bound with numeric_limits of the matching type. Expected output is `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_fast_width_limits(__gm__ int* out)
{
    out[0] = INT_FAST8_MIN == s::numeric_limits<s::int_fast8_t>::lowest();
    out[1] = INT_FAST8_MAX == s::numeric_limits<s::int_fast8_t>::max();
    out[2] = UINT_FAST8_MAX == s::numeric_limits<s::uint_fast8_t>::max();
    out[3] = INT_FAST16_MIN == s::numeric_limits<s::int_fast16_t>::lowest();
    out[4] = INT_FAST16_MAX == s::numeric_limits<s::int_fast16_t>::max();
    out[5] = UINT_FAST16_MAX == s::numeric_limits<s::uint_fast16_t>::max();
    out[6] = INT_FAST32_MIN == s::numeric_limits<s::int_fast32_t>::lowest();
    out[7] = INT_FAST32_MAX == s::numeric_limits<s::int_fast32_t>::max();
    out[8] = UINT_FAST32_MAX == s::numeric_limits<s::uint_fast32_t>::max();
    out[9] = INT_FAST64_MIN == s::numeric_limits<s::int_fast64_t>::lowest();
    out[10] = INT_FAST64_MAX == s::numeric_limits<s::int_fast64_t>::max();
    out[11] = UINT_FAST64_MAX == s::numeric_limits<s::uint_fast64_t>::max();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
