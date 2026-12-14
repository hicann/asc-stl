# asc::std::equality_comparable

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

Tests equality and inequality between two values of the same type, with results usable as conditions.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool equality_comparable = __weakly_equality_comparable_with<T, T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept equality_comparable = __weakly_equality_comparable_with<T, T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- == and != on const lvalue references of T are valid and the results are boolean-testable; the equality relation on values must also be reflexive, symmetric, and transitive. The condition query does not automatically prove these equivalence relation semantics.

## Example

### SIMT programming: Mark matching label pairs

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_equality_comparable {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::equality_comparable<T>);
    return x == y ? 1 : 0;
}
}

__global__ void apply_equality_comparable(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_equality_comparable::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
