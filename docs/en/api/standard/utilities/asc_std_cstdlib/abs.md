# asc::std::abs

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

Include `<asc/std/cstdlib>` for integral and floating-point absolute values.

## Function Prototype

```cpp
namespace asc::std {
constexpr int abs(int value) noexcept;
constexpr long abs(long value) noexcept;
constexpr long long abs(long long value) noexcept;
[[nodiscard]] constexpr float abs(float value) noexcept;
[[nodiscard]] constexpr double abs(double value) noexcept;
#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
[[nodiscard]] constexpr long double abs(long double value) noexcept;
#endif
}
```

## Parameters

`value` is the argument whose absolute value is required. For example, `-3`, `-3L` and `-3LL` select the `int`, `long` and `long long` overloads. `-3.0f` selects `float` and `-3.0` selects `double`. On a host with `long double` enabled, `-3.0L` selects that overload.

## Return Value

The magnitude has the input type. Floating-point overloads clear the sign bit, so negative zero becomes positive zero and a NaN stays a NaN.

## Constraints

The integral magnitude must fit the original type. The long double overload is declared only in host configurations with long double support.

## Example

`out` points to global memory with room for 5 `int` values. The first three calls select int, long, and long long. The last two check float and a double magnitude evaluated at compile time. Expected output: `[3, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

constexpr bool double_abs_ok = s::abs(-2.5) == 2.5;

extern "C" __global__ __vector__ void example_cstdlib_abs(__gm__ int* out)
{
    out[0] = s::abs(-3);
    out[1] = s::abs(-4L) == 4L;
    out[2] = s::abs(-5LL) == 5LL;
    out[3] = s::abs(-1.5f) == 1.5f;
    out[4] = double_abs_ok;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
