# asc::std::equivalence_relation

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

Tests a two-argument predicate used to express equivalence. An equivalence relation must also be reflexive, symmetric and transitive, as integer equality is.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool equivalence_relation = relation<R, T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class R, class T, class U>
concept equivalence_relation = relation<R, T, U>;
}
```

R is the binary predicate type. T and U are the element types. Calls with (T,T), (U,U), (T,U) and (U,T) must all yield Boolean-testable results.

## Constraints

- The syntactic condition is relation<R,T,U>; it additionally requires the relation to be reflexive, symmetric, and transitive. The compiler does not automatically prove these mathematical properties.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Equal takes two ints, and short arguments convert to int. An int* cannot convert to int, making the mixed pointer case fail. Integer equality also obeys reflexivity, symmetry and transitivity. The implementer is responsible for these mathematical properties. AlwaysFalse passes the type check, yet comparing 2 with itself returns false. It violates reflexivity and cannot serve as an equivalence relation. Expected output: `[1, 0, 1, 1, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Equal {
    CANN_ASC_STL_API bool operator()(int a, int b) const { return a == b; }
};

struct AlwaysFalse { CANN_ASC_STL_API bool operator()(int, int) const { return false; } };

extern "C" __global__ __vector__ void example_concepts_equivalence_relation(__gm__ int* out)
{
    out[0] = s::equivalence_relation<Equal, int, short>;
    out[1] = s::equivalence_relation<Equal, int, int*>;
    out[2] = s::equivalence_relation<Equal, int, int>;
    out[3] = s::equivalence_relation<AlwaysFalse, int, int>;
    out[4] = AlwaysFalse{}(2, 2);
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
