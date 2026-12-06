# asc::std::unsigned_integral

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

Header: `<asc/std/concepts>`.

Tests whether a type is integral and unsigned. This condition includes bool.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool unsigned_integral = integral<T> && !signed_integral<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept unsigned_integral = integral<T> && !signed_integral<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- T satisfies `integral<T>` but not `signed_integral<T>`; consistent with the standard definition, bool also satisfies this condition.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Unsigned int passes and int fails. The condition asks for an integral type that is not signed, which also includes bool. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_unsigned_integral(__gm__ int* out)
{
    out[0] = s::unsigned_integral<unsigned int>;
    out[1] = s::unsigned_integral<int>;
    out[2] = s::unsigned_integral<bool>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
