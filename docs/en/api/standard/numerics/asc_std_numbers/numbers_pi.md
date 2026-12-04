# asc::std::numbers::pi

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

`asc::std::numbers::pi` represents the ratio of a circle’s circumference to its diameter. This named object is declared `inline constexpr double`. Its binary64 value is approximately 3.1415926535897931.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
inline constexpr double pi = 0x1.921fb54442d18469898cc51701b8p+1;
}
```

## Constraints

- The object is available in C++17 and C++20. It takes no template or function arguments. The binary64 value is rounded independently. Widening `pi_v<float>` to double preserves only its binary32 approximation.
- A kernel may read the constant at compile time and write an integer result. On the 950 target, BiSheng rejects multiplication of a runtime double loaded from GM in an AI Core function, including a SIMT build.

## Example

The kernel writes four integers to `out` in global memory. The constant is the ratio of a circle’s circumference to its diameter, approximately 3.1415926535897931. In this example, the circumference of a unit circle is about 6.283. Both values are multiplied by 1000 and converted to int, discarding the fractional part. The double constant equals the 64-bit floating-point literal `0x1.921fb54442d18p+1` and differs from the widened float value. Both comparisons are evaluated at compile time. Expected output: `[3141, 6283, 1, 0]`.

```cpp
#include <asc/std/numbers>
#include <asc/std/type_traits>

namespace s = asc::std;

namespace {
static_assert(s::is_same_v<decltype(s::numbers::pi), const double>);
constexpr double value = s::numbers::pi;
constexpr double result = 2 * value;
constexpr bool exact_binary64 = value == 0x1.921fb54442d18p+1;
constexpr bool equals_widened_float = value == static_cast<double>(s::pi_v<float>);
constexpr int scaled_value = static_cast<int>(1000 * value);
constexpr int scaled_result = static_cast<int>(1000 * result);
}

extern "C" __global__ __vector__ void example_numbers_numbers_pi(__gm__ int* out)
{
    out[0] = scaled_value;
    out[1] = scaled_result;
    out[2] = exact_binary64;
    out[3] = equals_widened_float;
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
