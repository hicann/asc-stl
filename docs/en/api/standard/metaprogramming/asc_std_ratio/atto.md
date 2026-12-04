# asc::std::atto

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

`asc::std::atto` is the SI prefix ratio with scale `10^-18` relative to the base unit.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

```cpp
namespace asc::std {
using atto = ratio<1LL, 1000000000000000000LL>;
} // namespace asc::std
```

## Constraints

Use this predefined type directly as a template argument. Its `num` and `den` members give the numerator and denominator of the unit conversion factor.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. atto is a ratio type. One prefixed unit equals 1/1000000000000000000 of a base unit. Compare its intmax_t numerator and denominator directly. Dividing one by the ratio gives the reverse conversion factor 1000000000000000000/1. Comparing two named prefixes, one femto unit equals 1000 atto units. The last two entries are the numerator and denominator of that conversion. Expected output: `[1, 1, 1, 1000, 1]`.

```cpp
#include <asc/std/ratio>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_atto(__gm__ int* out)
{
    using scale = s::atto;
    using reciprocal = s::ratio_divide<s::ratio<1>, scale>;
    out[0] = scale::num == 1LL;
    out[1] = scale::den == 1000000000000000000LL;
    out[2] = reciprocal::num == 1000000000000000000LL && reciprocal::den == 1LL;
    using between = s::ratio_divide<s::femto, s::atto>;
    out[3] = between::num;
    out[4] = between::den;
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
