# asc::std::floating_point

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

Tests whether a type is a floating-point type, including its const and volatile forms.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool floating_point = is_floating_point_v<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept floating_point = is_floating_point_v<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- `is_floating_point_v<T>` is true, determined by the floating-point type traits supported by the product.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Const float remains a floating-point type. Int is integral, while double& is a reference type even though it refers to a floating-point value. Expected output: `[1, 0, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_floating_point(__gm__ int* out)
{
    out[0] = s::floating_point<const float>;
    out[1] = s::floating_point<int>;
    out[2] = s::floating_point<double&>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
