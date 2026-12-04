# asc::std::strict_weak_order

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

Tests whether the comparator can be called for the supplied types. A strict weak order must also obey ordering rules, including that no value precedes itself.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool strict_weak_order = relation<R, T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class R, class T, class U>
concept strict_weak_order = relation<R, T, U>;
}
```

R is the binary predicate type. T and U are the element types. Calls with (T,T), (U,U), (T,U) and (U,T) must all yield Boolean-testable results.

## Constraints

- The syntactic condition is relation<R,T,U>; it additionally requires the strict relation to be irreflexive and transitive, and the equivalence relation defined by mutual non-less-than to be transitive. The compiler does not automatically prove these mathematical properties.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Less takes two ints, and short arguments convert to int. An int* cannot convert to int, making the mixed pointer case fail. Integer less-than never puts a value before itself, and the ordering is transitive. The compiler checks call expressions. The implementer also needs to ensure the ordering laws hold. LessEqual passes the type check, yet it orders 2 before itself. This violates the irreflexivity required of a strict weak order. Expected output: `[1, 0, 1, 1, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const { return a < b; }
};

struct LessEqual { CANN_ASC_STL_API bool operator()(int a, int b) const { return a <= b; } };

extern "C" __global__ __vector__ void example_concepts_strict_weak_order(__gm__ int* out)
{
    out[0] = s::strict_weak_order<Less, int, short>;
    out[1] = s::strict_weak_order<Less, int, int*>;
    out[2] = s::strict_weak_order<Less, int, int>;
    out[3] = s::strict_weak_order<LessEqual, int, int>;
    out[4] = LessEqual{}(2, 2);
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
