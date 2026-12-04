# asc::std::ratio_greater_equal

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

`asc::std::ratio_greater_equal` compares the numerical values of the ratio types `R1` and `R2`. The result is true for `R1 >= R2`. Read the Boolean result from its `value` member.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

```cpp
namespace asc::std {
template<class R1, class R2> struct ratio_greater_equal;
} // namespace asc::std
```

## Constraints

Supply two `ratio` types. Comparison uses the reduced numerator and denominator, so `ratio<2, 4>` and `ratio<1, 2>` compare equal.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Pass two ratio types. The class template’s value member tests left >= right. The first pair represents the same value (1/2 and −2/−4). The next pairs compare −1/2 with 1/2 in both orders. The last two entries read the class object through operator() and its bool conversion for two large fractions close to 1. L=1−1/M is greater than R=1−1/(M−1), although directly multiplying the cross products would exceed 64 bits. Expected output: `[1, 0, 1, 1, 1]`.

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_greater_equal(__gm__ int* out)
{
    using half = s::ratio<1, 2>;
    using same = s::ratio<-2, -4>;
    using negative = s::ratio<1, -2>;
    out[0] = s::ratio_greater_equal<half, same>::value;
    out[1] = s::ratio_greater_equal<negative, half>::value;
    out[2] = s::ratio_greater_equal<half, negative>::value;
    constexpr s::intmax_t M = 9223372036854775807LL;
    using L = s::ratio<M - 1, M>;
    using R = s::ratio<M - 2, M - 1>;
    using relation = s::ratio_greater_equal<L, R>;
    static_assert(s::is_same_v<typename relation::value_type, bool>);
    out[3] = relation{}();
    out[4] = static_cast<bool>(relation{});
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
