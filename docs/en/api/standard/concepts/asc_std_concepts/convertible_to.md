# asc::std::convertible_to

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

Checks whether the source type supports both implicit and explicit conversion to the target type. The two conversions must produce equivalent values.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class From, class To>
inline constexpr bool convertible_to = __convertible_to_impl<From, To>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class From, class To>
concept convertible_to = is_convertible_v<From, To> && requires { static_cast<To>(::asc::std::declval<From>()); };
}
```

From is the source expression type. To is the destination type. Their order determines the direction of conversion.

## Constraints

- From is implicitly convertible to To and `static_cast<To>`(`declval<From>`()) is valid; the corresponding explicit and implicit conversions must also satisfy consistent value semantics.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. A short converts implicitly to int. Constructing Count requires an explicit conversion, so the second check is false. Adding const to the pointed-to type is a valid conversion. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Count { CANN_ASC_STL_API explicit Count(int); };

extern "C" __global__ __vector__ void example_concepts_convertible_to(__gm__ int* out)
{
    out[0] = s::convertible_to<short, int>;
    out[1] = s::convertible_to<int, Count>;
    out[2] = s::convertible_to<int*, const int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
