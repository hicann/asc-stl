# asc::std::derived_from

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

Tests whether the first class is the base class itself or derives from it publicly and unambiguously.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Derived, class Base>
inline constexpr bool derived_from = __derived_from_impl<Derived, Base>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Derived, class Base>
concept derived_from = is_base_of_v<Base, Derived> && is_convertible_v<const volatile Derived*, const volatile Base*>;
}
```

The first argument, Derived, is the candidate derived class. The second, Base, is the candidate base class.

## Constraints

- `is_base_of_v<Base, Derived>` and `is_convertible_v<const volatile Derived*, const volatile Base*>` must both hold; different class types require public and unambiguous inheritance. The same non-union class type can satisfy this condition, while ordinary integer types do not satisfy it even when identical.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. Public inheritance permits the derived-to-base pointer conversion. Private inheritance blocks it. Base satisfies the constraint with itself, while two ints do not form a class inheritance relationship. Expected output: `[1, 0, 1, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Base {};
struct PublicChild : Base {};
class HiddenChild : private Base {};

extern "C" __global__ __vector__ void example_concepts_derived_from(__gm__ int* out)
{
    out[0] = s::derived_from<PublicChild, Base>;
    out[1] = s::derived_from<HiddenChild, Base>;
    out[2] = s::derived_from<Base, Base>;
    out[3] = s::derived_from<int, int>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
