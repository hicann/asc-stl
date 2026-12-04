# asc::std::ratio::den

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

`asc::std::ratio::den` stores the positive denominator of the reduced fraction.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

`asc::std::ratio<Numerator, Denominator>::den` is a static `constexpr` member of type `const intmax_t`. Its value is the absolute value of the denominator divided by the greatest common divisor, and the result is positive.

```cpp
using R = asc::std::ratio<6, -8>;
static_assert(R::num == -3);
static_assert(R::den == 4);
```

## Constraints

The denominator must be nonzero. This implementation takes the absolute value of each argument before reducing the fraction, so neither argument can be `INTMAX_MIN`. The resulting denominator is always positive.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. The intmax_t constant den is the positive denominator after reduction. The fraction 6/−8 becomes −3/4. Zero and a ratio with a single integer argument have denominator 1. The large negative denominator shares a factor of 2 with its numerator. Its normalized value is a positive intmax_t. Expected output: `[4, 1, 1, 1]`.

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_den(__gm__ int* out)
{
    out[0] = s::ratio<6, -8>::den;
    out[1] = s::ratio<0, -8>::den;
    out[2] = s::ratio<5>::den;
    using big = s::ratio<-2, -9223372036854775806LL>;
    static_assert(s::is_same_v<decltype(big::den), const s::intmax_t>);
    out[3] = big::den == 4611686018427387903LL;
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
