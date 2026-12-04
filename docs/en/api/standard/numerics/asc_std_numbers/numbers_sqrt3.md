# asc::std::numbers::sqrt3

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

`asc::std::numbers::sqrt3` represents the positive square root of 3. This named object is declared `inline constexpr double`. Its binary64 value is approximately 1.7320508075688772.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
inline constexpr double sqrt3 = 0x1.bb67ae8584caa73b25742d7078b8p+0;
}
```

## Constraints

- The object is available in C++17 and C++20. It takes no template or function arguments. The binary64 value is rounded independently. Widening `sqrt3_v<float>` to double preserves only its binary32 approximation.
- A kernel may read the constant at compile time and write an integer result. On the 950 target, BiSheng rejects multiplication of a runtime double loaded from GM in an AI Core function, including a SIMT build.

## Example

The kernel writes four integers to `out` in global memory. The constant is the square root of three, approximately 1.7320508075688772. In this example, a cube of side two has a space diagonal about 3.464 units long. Both values are multiplied by 1000 and converted to int, discarding the fractional part. The double constant equals the 64-bit floating-point literal `0x1.bb67ae8584caap+0` and differs from the widened float value. Both comparisons are evaluated at compile time. Expected output: `[1732, 3464, 1, 0]`.

```cpp
#include <asc/std/numbers>
#include <asc/std/type_traits>

namespace s = asc::std;

namespace {
static_assert(s::is_same_v<decltype(s::numbers::sqrt3), const double>);
constexpr double value = s::numbers::sqrt3;
constexpr double result = 2 * value;
constexpr bool exact_binary64 = value == 0x1.bb67ae8584caap+0;
constexpr bool equals_widened_float = value == static_cast<double>(s::sqrt3_v<float>);
constexpr int scaled_value = static_cast<int>(1000 * value);
constexpr int scaled_result = static_cast<int>(1000 * result);
}

extern "C" __global__ __vector__ void example_numbers_numbers_sqrt3(__gm__ int* out)
{
    out[0] = scaled_value;
    out[1] = scaled_result;
    out[2] = exact_binary64;
    out[3] = equals_widened_float;
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
