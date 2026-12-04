# asc::std::totally_ordered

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

Tests equality, inequality and ordering comparisons between values of the same type. The comparisons must describe a consistent total order.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool totally_ordered = __weakly_equality_comparable_with<T, T> && __partially_ordered_with<T, T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept totally_ordered = equality_comparable<T> && __partially_ordered_with<T, T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- T must be equality comparable, and const lvalues must support boolean tests of <, >, <=, and >=; the relation must satisfy total ordering semantics.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Signed and unsigned integers have equality and ordering operators. Record provides neither. The integer comparisons used here also obey the laws of a total order. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };

extern "C" __global__ __vector__ void example_concepts_totally_ordered(__gm__ int* out)
{
    out[0] = s::totally_ordered<int>;
    out[1] = s::totally_ordered<Record>;
    out[2] = s::totally_ordered<unsigned int>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
