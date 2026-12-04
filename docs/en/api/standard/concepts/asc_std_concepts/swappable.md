# asc::std::swappable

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

Tests whether two lvalues of the same type can be exchanged with `asc::std::ranges::swap`.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool swappable = __swappable_impl<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept swappable = requires(T& left, T& right) { ::asc::std::ranges::__swap_cpo{}(left, right); };
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- ranges::swap is usable on two lvalues of type T; usability is determined by dispatch to ADL, equal-length arrays, and move swap.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Two writable ints can exchange values, whereas two const ints cannot. Equal-length int arrays can be swapped element by element. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_swappable(__gm__ int* out)
{
    out[0] = s::swappable<int>;
    out[1] = s::swappable<const int>;
    out[2] = s::swappable<int[2]>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
