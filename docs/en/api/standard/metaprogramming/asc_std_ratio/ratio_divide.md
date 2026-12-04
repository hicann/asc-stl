# asc::std::ratio_divide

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

`asc::std::ratio_divide` takes two ratio types, `R1` and `R2`. The result is the reduced ratio type for `R1 / R2`, with members `num` and `den`.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

```cpp
namespace asc::std {
template <class R1, class R2>
using ratio_divide = typename __ratio_divide<R1, R2>::type;
}
```

## Constraints

Pass ratio types for `R1` and `R2`. The intermediate integers and the numerator and denominator of the reduced result must fit in `intmax_t`. The divisor must have a nonzero numerator (`R2::num != 0`).

## Example

For a single-core launch, `out` must hold at least 6 `int` values. Both arguments are ratio types. The first result is (−1/2) ÷ (1/3) = -3/2. Read its numerator and positive denominator. Dividing a nonzero ratio by itself gives 1/1. The divisor must have a nonzero numerator. Use the maximum 64-bit intmax_t as M. Dividing a nonzero large fraction by itself gives 1, and the denominator reduces to 1. Expected output: `[-3, 2, 1, 1, 1, 1]`.

```cpp
#include <asc/std/ratio>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_divide(__gm__ int* out)
{
    using left = s::ratio<1, -2>;
    using right = s::ratio<1, 3>;
    using result = s::ratio_divide<left, right>;
    using boundary = s::ratio_divide<left, left>;
    out[0] = result::num;
    out[1] = result::den;
    out[2] = boundary::num;
    out[3] = boundary::den;
    constexpr s::intmax_t M = 9223372036854775807LL;
    using wide = s::ratio_divide<s::ratio<M, 3>, s::ratio<M, 3>>;
    out[4] = wide::num;
    out[5] = wide::den;
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
