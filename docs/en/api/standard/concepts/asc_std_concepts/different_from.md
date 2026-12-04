# asc::std::different_from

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

Tests whether two types differ after removing references and top-level const and volatile.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

T and U are the types to compare. This ASC-STL extension removes references and top-level qualifiers before testing for distinct types.

## Constraints

- After removing references and cv-qualifiers from the two types, they do not satisfy same_as; for example, int and const int& are not different underlying types.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. The comparison strips references and top-level const and volatile. Both types in the second pair become int. In the final pair const qualifies the pointee, so the pointer types remain different. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_different_from(__gm__ int* out)
{
    out[0] = s::different_from<int, long>;
    out[1] = s::different_from<const int&, int&&>;
    out[2] = s::different_from<int*, const int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
