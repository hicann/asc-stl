# asc::std::imaxdiv_t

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

Include `<asc/std/cinttypes>`.

`asc::std::imaxdiv_t` is the result of `imaxdiv`. Both fields have type `intmax_t`: `quot` holds the quotient and `rem` the remainder.

## Declaration

```cpp
namespace asc::std {
struct imaxdiv_t {
    intmax_t quot;
    intmax_t rem;
};
} // namespace asc::std
```

## Constraints

quot holds the quotient truncated toward zero and rem holds the signed remainder. For a representable quotient and nonzero divisor, quot × denominator + rem reconstructs the numerator.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Both quot and rem are intmax_t fields. For −17 divided by 5 they contain −3 and −2, which reconstruct −17 as (−3)×5−2. The exact division 12/4 gives quotient three and zero remainder. Expected output: `[-3, -2, 1, 3, 0]`.

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxdiv_t(__gm__ int* out)
{
    const s::imaxdiv_t parts = s::imaxdiv(s::intmax_t{-17}, s::intmax_t{5});
    const s::imaxdiv_t exact = s::imaxdiv(s::intmax_t{12}, s::intmax_t{4});
    out[0] = static_cast<int>(parts.quot);
    out[1] = static_cast<int>(parts.rem);
    out[2] = parts.quot * 5 + parts.rem == -17;
    out[3] = static_cast<int>(exact.quot);
    out[4] = static_cast<int>(exact.rem);
}
```


## Related APIs

- [API list for this header](asc_std_cinttypes.md)
