# asc::std::ratio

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

`asc::std::ratio` takes an `intmax_t` numerator and denominator as template arguments. The denominator defaults to 1. `num` and `den` give the reduced fraction, and `type` names the ratio formed from those reduced integers.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

```cpp
namespace asc::std {
template<intmax_t Numerator, intmax_t Denominator = 1> class ratio;
} // namespace asc::std
```

## Constraints

The denominator must be nonzero. This implementation takes the absolute value of each argument before reducing the fraction, so neither argument can be `INTMAX_MIN`. The resulting denominator is always positive.

## Example

For a single-core launch, `out` must hold at least 8 `int` values. The arguments are compile-time integers. Supplying only 5 selects the default denominator 1. The fraction 6/−8 reduces to −3/4, and a zero numerator normalizes to 0/1. The denominator must be nonzero. Both num and den are const intmax_t. The normalized type is ratio<-3,4>, while the original specialization still retains its template arguments 6 and −8. Expected output: `[5, 1, -3, 4, 0, 1, 1, 0]`.

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio(__gm__ int* out)
{
    using whole = s::ratio<5>;
    using fraction = s::ratio<6, -8>;
    using zero = s::ratio<0, -8>;
    out[0] = whole::num;
    out[1] = whole::den;
    out[2] = fraction::num;
    out[3] = fraction::den;
    out[4] = zero::num;
    out[5] = zero::den;
    using same_fraction = s::ratio<-3, 4>;
    static_assert(s::is_same_v<decltype(fraction::num), const s::intmax_t>);
    static_assert(s::is_same_v<decltype(fraction::den), const s::intmax_t>);
    out[6] = s::is_same_v<fraction::type, same_fraction>;
    out[7] = s::is_same_v<fraction, same_fraction>;
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
