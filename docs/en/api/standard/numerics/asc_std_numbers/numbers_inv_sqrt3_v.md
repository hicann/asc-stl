# asc::std::numbers::inv_sqrt3_v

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

Header: `<asc/std/numbers>`.

`asc::std::numbers::inv_sqrt3_v` represents the reciprocal of the positive square root of 3, 1/√3. Its float instantiation is approximately 0.577350259.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
template<class Tp> inline constexpr Tp inv_sqrt3_v = __numbers<Tp>::__inv_sqrt3();
}
```

## Constraints

- Both C++17 and C++20 are supported. The type template parameter `Tp` has only a float implementation. Instantiating int, double or long double triggers a compile-time assertion.
- The two qualified forms, `asc::std::inv_sqrt3_v<float>` and `asc::std::numbers::inv_sqrt3_v<float>`, yield the same binary32 value. The separate named double object is `asc::std::numbers::inv_sqrt3`.

## Example

The kernel writes four integers to `out` in global memory. The constant is the reciprocal of the square root of three, approximately 0.5773503. In this example, adding three equal components gives about 1.732. Both values are multiplied by 1000 and converted to int, discarding the fractional part. `out[2]` reads the 32 bits of the float as the integer `0x3f13cd3a`. The two qualified names give the same value, so `out[3]` is 1. Expected output: `[577, 1732, 1058262330, 1]`.

```cpp
#include <asc/std/numbers>
#include <asc/std/type_traits>
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_numbers_numbers_inv_sqrt3_v(__gm__ int* out)
{
    static_assert(s::is_same_v<decltype(s::numbers::inv_sqrt3_v<float>), const float>);
    constexpr float value = s::numbers::inv_sqrt3_v<float>;
    constexpr float result = 3 * value;
    out[0] = static_cast<int>(1000 * value);
    out[1] = static_cast<int>(1000 * result);
    const unsigned binary32_bits = s::bit_cast<unsigned>(value);
    out[2] = static_cast<int>(binary32_bits);
    out[3] = s::inv_sqrt3_v<float> == s::numbers::inv_sqrt3_v<float>;
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
