# asc::std::imaxdiv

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

`asc::std::imaxdiv` divides two `intmax_t` integers and returns the quotient and remainder together.

## Function Prototype

```cpp
namespace asc::std {
constexpr imaxdiv_t imaxdiv(intmax_t numerator, intmax_t denominator) noexcept;
}  // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `intmax_t`. |
| `denominator` | Input | The divisor, of type `intmax_t`. This implementation uses 1 when the argument is zero. |

## Return Value

| Return type | Description |
| --- | --- |
| `imaxdiv_t` | `quot` is the quotient rounded toward zero. A nonzero remainder (`rem`) has the sign of the dividend. |

## Constraints

Exclude the minimum intmax_t divided by −1, whose quotient cannot be represented. This implementation substitutes one for a zero denominator and returns {numerator, 0}. Code that must also work with standard C division should exclude a zero divisor.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. Both arguments are intmax_t. The quotients for −17/5 and 17/(−5) truncate toward zero to −3. The remainders are −2 and 2. ASC-STL replaces a zero divisor with one, so (7, 0) returns quotient seven and remainder zero. Expected output: `[-3, -2, -3, 2, 7, 0]`.

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxdiv(__gm__ int* out)
{
    using T = s::intmax_t;
    const auto negative = s::imaxdiv(T{-17}, T{5});
    const auto reversed = s::imaxdiv(T{17}, T{-5});
    const auto guarded = s::imaxdiv(T{7}, T{0});
    out[0] = static_cast<int>(negative.quot);
    out[1] = static_cast<int>(negative.rem);
    out[2] = static_cast<int>(reversed.quot);
    out[3] = static_cast<int>(reversed.rem);
    out[4] = static_cast<int>(guarded.quot);
    out[5] = static_cast<int>(guarded.rem);
}
```


## Related APIs

- [API list for this header](asc_std_cinttypes.md)
