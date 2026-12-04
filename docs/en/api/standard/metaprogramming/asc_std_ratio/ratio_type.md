# asc::std::ratio::type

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

Header: `<asc/std/ratio>`.

`asc::std::ratio::type` names the normalized ratio type formed from the reduced `num` and `den`.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

Member of: [`asc::std::ratio`](ratio.md).

```cpp
// Declared inside asc::std::ratio.
using type = ratio<num, den>;
```

## Constraints

The denominator must be nonzero. This implementation takes the absolute value of each argument before reducing the fraction, so neither argument can be `INTMAX_MIN`. The resulting denominator is always positive.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. The nested type rebuilds the ratio from its reduced integers. Although 6/−8 and −3/4 have equal numerical values, their original template arguments differ, so the original and reduced types differ. Zero reduces to ratio<0,1>. Normalizing again preserves the type. ratio_equal compares numerical values and therefore returns true for the original and normalized forms. Expected output: `[1, 0, 1, 1, 1]`.

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_type(__gm__ int* out)
{
    using input = s::ratio<6, -8>;
    using reduced = input::type;
    out[0] = s::is_same_v<reduced, s::ratio<-3, 4>>;
    out[1] = s::is_same_v<input, reduced>;
    out[2] = s::is_same_v<s::ratio<0, -8>::type, s::ratio<0>>;
    out[3] = s::is_same_v<reduced::type, reduced>;
    out[4] = s::ratio_equal<input, reduced>::value;
}
```

## Related APIs

- [`asc::std::ratio`](ratio.md)
- [API list for this header](asc_std_ratio.md)
