# asc::std::div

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

Header: `<asc/std/cstdlib>`.

`asc::std::div` computes both the integer quotient and remainder and returns the corresponding result structure.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
constexpr div_t div(int numerator, int denominator) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
constexpr ldiv_t div(long numerator, long denominator) noexcept;
} // namespace asc::std
```

### Prototype 3

```cpp
namespace asc::std {
constexpr lldiv_t div(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `int`. |
| `denominator` | Input | The divisor, of type `int`. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long`. |
| `denominator` | Input | The divisor, of type `long`. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long long`. |
| `denominator` | Input | The divisor, of type `long long`. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `div_t` | `quot` holds the quotient and `rem` the remainder. Both have type `int`. |
| Prototype 2 | `ldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long`. |
| Prototype 3 | `lldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long long`. |

## Constraints

ASC-STL substitutes 1 for a zero denominator. The quotient then equals the numerator and the remainder is zero. The quotient must fit the signed result type. Dividing its minimum by −1 would overflow.

## Example

`out` points to global memory with room for 8 `int` values. The literal suffixes select the int, long, and long long overloads and their corresponding result types. The quotient truncates toward zero. A nonzero remainder has the numerator’s sign. Using the effective denominator, the numerator equals quotient × denominator + remainder. The last pair checks ASC-STL’s zero-denominator handling. Dividing −9 by the substituted value 1 gives −9 and 0. Expected output: `[-2, -1, -2, 1, 2, -1, -9, 0]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_div(__gm__ int* out)
{
    const s::div_t i = s::div(-7, 3);
    const s::ldiv_t l = s::div(7L, -3L);
    const s::lldiv_t ll = s::div(-7LL, -3LL);
    out[0] = i.quot; out[1] = i.rem;
    out[2] = static_cast<int>(l.quot); out[3] = static_cast<int>(l.rem);
    out[4] = static_cast<int>(ll.quot); out[5] = static_cast<int>(ll.rem);
    const auto zero = s::div(-9, 0);
    out[6] = static_cast<int>(zero.quot);
    out[7] = static_cast<int>(zero.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
