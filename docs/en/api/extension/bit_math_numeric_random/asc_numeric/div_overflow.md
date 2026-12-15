# asc::div_overflow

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

Header: `<asc/numeric>`.

Computes the integer quotient rounded toward zero and checks for division by zero or an unrepresentable quotient.

## Function Prototype

```cpp
namespace asc {
template <class T>
[[nodiscard]] constexpr asc::std::optional<T> div_overflow(T left, T right) noexcept;
template <class T>
[[nodiscard]] constexpr bool div_overflow(T left, T right, T& result) noexcept;
}  // namespace asc
```

## Parameters

| Parameter | Kind | Description |
| --- | --- | --- |
| `T` | Template | The common supported integer type. |
| `left` | Input | Left operand passed by value. |
| `right` | Input | Right operand passed by value. |
| `result` | Output | Present only in the output-reference form; always written on success or failure. |

## Return Value

Success returns an engaged optional, including when the result is zero. Failure returns `nullopt`. Check presence with `has_value()` or a boolean test before dereferencing.

The output-reference overload writes the result and returns `false` on success. On failure it writes zero and returns `true`. The output may alias an input.

Division by zero and an unrepresentable quotient both return an empty optional, without a separate error code.

## Constraints

A zero divisor fails. A signed minimum divided by -1 fails when the quotient is unrepresentable. For example, -7 divided by 3 succeeds with -2.

- T, To and From are unqualified signed char, short, int, long, long long or their five unsigned counterparts, with at most 64 value-plus-sign bits. Fixed-width and size aliases follow their underlying types.
- bool, plain/wide/UTF characters, enums, floating-point, extended integers and low-precision wrappers do not participate in function overloads.
- Arithmetic deduces one common T. Ordinary argument conversions before a call with explicit T are outside the check; use overflow_cast first when needed.
- C++17 and C++20 share the same contract. Pure Host usage needs no SDK. Initial Device support covers corresponding scalar integer operations on Ascend950PR/950DT CANN/BiSheng SIMT and ordinary SIMD scalar code.

## Example

```cpp
#include <asc/numeric>

bool verify_example()
{
    const auto quotient = asc::div_overflow(-7, 3);
    int value = 9;
    const bool failed = asc::div_overflow(value, 0, value);
    return quotient && *quotient == -2 && failed && value == 0;
}
```

## Related APIs

- [<asc/numeric>](asc_numeric.md)
