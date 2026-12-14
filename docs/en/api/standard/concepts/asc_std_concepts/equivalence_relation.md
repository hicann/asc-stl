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

### SIMT programming: Mark labels in the same equivalence class

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_equivalence_relation {
struct Equal {
    CANN_ASC_STL_API bool operator()(int a, int b) const noexcept { return a == b; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::equivalence_relation<Equal, T, T>);
    return Equal{}(x, y) ? 1 : 0;
}
}

__global__ void apply_equivalence_relation(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_equivalence_relation::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
