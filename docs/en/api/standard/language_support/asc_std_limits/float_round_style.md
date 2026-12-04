# asc::std::float_round_style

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

Header: `<asc/std/limits>`.

`asc::std::float_round_style` lists the rounding categories used by floating-point operations.

Standard semantics reference: [cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits).

## Declaration

```cpp
namespace asc::std {
enum float_round_style {
    round_indeterminate = -1, round_toward_zero = 0, round_to_nearest = 1,
    round_toward_infinity = 2, round_toward_neg_infinity = 3
};
}
```

## Constraints

- This is an unscoped enum with the complete set of enumerator definitions; the enumeration constants are in the asc::std namespace.
- numeric_limits reports the representation or rounding characteristics of the queried type; the enumeration values themselves do not change the hardware floating-point state.

## Example

For a single-core launch, `out` must hold at least 7 `int` values. Read the rounding style advertised by each type. Float reports rounding to the nearest representable value, and int reports rounding toward zero. The remaining entries are the enum codes for indeterminate, toward zero, to nearest, toward positive infinity and toward negative infinity. Expected output: `[1, 1, -1, 0, 1, 2, 3]`.

```cpp
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_limits_float_round_style(__gm__ int* out)
{
    const s::float_round_style mode = s::numeric_limits<float>::round_style;
    out[0] = mode == s::round_to_nearest;
    out[1] = s::numeric_limits<int>::round_style == s::round_toward_zero;
    out[2] = static_cast<int>(s::round_indeterminate);
    out[3] = static_cast<int>(s::round_toward_zero);
    out[4] = static_cast<int>(s::round_to_nearest);
    out[5] = static_cast<int>(s::round_toward_infinity);
    out[6] = static_cast<int>(s::round_toward_neg_infinity);
}
```

## Related APIs

- [API list for this header](asc_std_limits.md)
