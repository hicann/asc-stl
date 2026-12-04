# asc::std::common_reference_with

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

Tests whether both types can convert to a common reference type that stays the same when the arguments are reversed.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool common_reference_with = __common_reference_with_impl<T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept common_reference_with = same_as<common_reference_t<T, U>, common_reference_t<U, T>> &&
    convertible_to<T, common_reference_t<T, U>> && convertible_to<U, common_reference_t<T, U>>;
}
```

T and U are the two types to express through a common reference or value. Preserve the reference and const qualifiers of each input.

## Constraints

- common_reference_t<T,U> and common_reference_t<U,T> must be the same, and both T and U must be convertible to that common reference type.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Both int& and const int& convert to const int&. An int reference and an int pointer have no common representation. The final pair can share a const int* value. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_common_reference_with(__gm__ int* out)
{
    out[0] = s::common_reference_with<int&, const int&>;
    out[1] = s::common_reference_with<int&, int*>;
    out[2] = s::common_reference_with<int*&, const int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
