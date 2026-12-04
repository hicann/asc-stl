# asc::std::saturating_div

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

Header: `<asc/std/numeric>`.

`asc::std::saturating_div` computes the quotient of two integers of the same type; when the signed minimum value is divided by `-1`, it returns the maximum value of `T`.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T saturating_div(T left, T right) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The integer type participating in the saturating division. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left integer operand of the saturating division. |
| `right` | Input | The right integer operand of the saturating division. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | The integer result clamped to the boundaries of the target type. |

## Constraints

- The standard integer types `signed char`, `unsigned char`, `short`, `unsigned short`, `int`, `unsigned int`, `long`, `unsigned long`, `long long`, and `unsigned long long` can be used; `bool`, plain `char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`, and floating-point types are not accepted.
- When template arguments are not explicitly specified, the two inputs must deduce the same `T`; the integral promotion usually applied in arithmetic operations is not performed.
- Can be called in Host, AI Core SIMD programming, and AI Core SIMT programming; the interface is `constexpr` and does not throw.
- The divisor `right` must not be 0; saturation does not provide a valid result for division by zero.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Dividing −128 by −1 exceeds the signed 8-bit maximum and yields 127. Dividing −7 by 2 truncates toward zero to −3. The divisor must be nonzero. The minimum divided by 1 stays at the lower bound. Unsigned 255/2 yields integer 127, and zero is a valid dividend. Expected output in order: `[127, -3, -128, 127, 0]`.

```cpp
#include <asc/std/numeric>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_saturating_div(__gm__ int* out)
{
    out[0] = s::saturating_div<signed char>(-128, -1);
    out[1] = s::saturating_div<signed char>(-7, 2);
    out[2] = s::saturating_div<signed char>(-128, 1);
    out[3] = s::saturating_div<unsigned char>(255, 2);
    out[4] = s::saturating_div<signed char>(0, -1);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
