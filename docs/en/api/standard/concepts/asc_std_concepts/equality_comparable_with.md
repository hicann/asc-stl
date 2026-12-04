# asc::std::equality_comparable_with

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

Tests equality and inequality across two types. Each type and their common reference must also support equality comparisons.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool equality_comparable_with = __equality_comparable_with_impl<T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept equality_comparable_with = equality_comparable<T> && equality_comparable<U> &&
    common_reference_with<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>> &&
    equality_comparable<common_reference_t<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>>> &&
    __weakly_equality_comparable_with<T, U>;
}
```

T and U are the two types being checked together. Each may carry const, volatile or reference qualifiers.

## Constraints

- Each of the two types is equality comparable, their const lvalues have a compatible and equality comparable common reference, and cross-type == and != are supported in both directions.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Int and short support cross-type equality. An ordinary int and an int pointer do not. Making the pointee const still permits address equality. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_equality_comparable_with(__gm__ int* out)
{
    out[0] = s::equality_comparable_with<int, short>;
    out[1] = s::equality_comparable_with<int*, int>;
    out[2] = s::equality_comparable_with<int*, const int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
