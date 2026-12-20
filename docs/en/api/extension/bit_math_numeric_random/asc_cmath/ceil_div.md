# asc::ceil_div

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

Header: `<asc/cmath>`.

Returns the exact integer quotient rounded toward positive infinity, for all signed operand combinations.

## Function Prototype

```cpp
namespace asc {
template<class T>
[[nodiscard]] constexpr T ceil_div(T a, T b) noexcept;
}
```

## Parameters

Parameter names, types and order are shown in the prototype. T is the integer input/result type; E is an independently selected exponent type, without usual arithmetic conversion with the base.

## Return Value

`T` — Returns the exact integer quotient rounded toward positive infinity, for all signed operand combinations.

## Constraints

The divisor is nonzero and the final result is representable in T. An unrepresentable minimum/-1 quotient violates the precondition. Zero divided by a nonzero value is zero. A representable result does not require a+b-1 to be representable.

Integer templates accept only signed char, short, int, long, long long and their five unsigned counterparts, with at most 64 value/sign bits. Aliases follow their actual type. bool, plain/other character types, enums, floating types and low-precision wrappers are excluded by substitution. Binary operands have the same T; explicitly unify representable values before calling.

A violated numerical precondition prevents constant evaluation. Define `ASC_ENABLE_ASSERTIONS` to terminate on a runtime violation. With checks off, the behavior of an invalid call is undefined. C++17/20 constexpr and noexcept are supported. Integer promotion does not change the T result. Available on Host, 950PR/950DT SIMT and ordinary SIMD scalar control code.

## Example

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::ceil_div(-7, 3) == -2 && asc::ceil_div(7, -3) == -2;
}
```

## Related APIs

- [Header API list](asc_cmath.md)
