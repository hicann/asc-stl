# asc::std::integral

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

Tests whether a type is integral. This includes character types and bool.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool integral = is_integral_v<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept integral = is_integral_v<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- `is_integral_v<T>` is true, including bool and the corresponding cv-qualified types.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. Top-level const leaves int integral. Float is floating-point. Bool is an integral type despite having only two values. The helper twice uses this condition as a constrained template parameter when native concepts are available and with enable_if_t in C++17. Passing the int value 4 writes 8. Expected output: `[1, 0, 1, 8]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
template <s::integral T>
#else
template <class T, s::enable_if_t<s::integral<T>, int> = 0>
#endif
CANN_ASC_STL_API constexpr T twice(T value)
{
    return value + value;
}

extern "C" __global__ __vector__ void example_concepts_integral(__gm__ int* out)
{
    out[0] = s::integral<const int>;
    out[1] = s::integral<float>;
    out[2] = s::integral<bool>;
    out[3] = twice(4);
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
