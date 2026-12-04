# asc::std::gcd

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

`asc::std::gcd` computes the greatest common divisor of two integers.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class T, class U> constexpr common_type_t<T, U> gcd(T left, U right);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The integer type of the left operand; excludes bool. |
| `U` | The integer type of the right operand; excludes bool. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left integer operand for computing the greatest common divisor. |
| `right` | Input | The right integer operand for computing the greatest common divisor. |

## Return Value

| Return type | Description |
| --- | --- |
| `common_type_t<T, U>` | The computed greatest common divisor of the two integers. |

## Constraints

- The template parameters `T` and `U` must be integer types and not `bool`; otherwise a compile-time assertion is triggered.
- The absolute values of both parameters must be representable by the common result type `common_type_t<T, U>`; otherwise the result is undefined.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. The two ints are compared by magnitude. The greatest common divisor of −12 and 18 is 6. A single zero gives the other magnitude, and two zeros give 0. For int and unsigned int the common result type is unsigned int. The magnitudes of −18 and 24 give 6, while 17 and 1 are coprime. Expected output in order: `[6, 9, 0, 6, 1]`.

```cpp
#include <asc/std/numeric>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_gcd(__gm__ int* out)
{
    out[0] = s::gcd(-12, 18);
    out[1] = s::gcd(0, 9);
    out[2] = s::gcd(0, 0);
    out[3] = static_cast<int>(s::gcd(-18, 24U));
    out[4] = s::gcd(17, 1);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
