# asc::std::common_with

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

Tests whether both types convert to the same common value type and have compatible common references.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool common_with = __common_with_impl<T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept common_with = same_as<common_type_t<T, U>, common_type_t<U, T>> &&
    requires {
        static_cast<common_type_t<T, U>>(::asc::std::declval<T>());
        static_cast<common_type_t<T, U>>(::asc::std::declval<U>());
    } && common_reference_with<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>> &&
    common_reference_with<add_lvalue_reference_t<common_type_t<T, U>>,
        common_reference_t<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>>>;
}
```

T and U are the two candidate types. The test checks their common type and the corresponding common references.

## Constraints

- The common_type in both directions must be the same, and both T and U must be explicitly convertible to that common type; the const lvalue references of the two must have a compatible common reference, and that reference must also be compatible with the lvalue reference of the common value type.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. The common type of short and int is int. An int pointer and an ordinary integer have no common type. Both pointer types in the final pair can be represented by const int*. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_common_with(__gm__ int* out)
{
    out[0] = s::common_with<short, int>;
    out[1] = s::common_with<int*, int>;
    out[2] = s::common_with<int*, const int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
