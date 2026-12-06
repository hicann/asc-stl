# asc::std::assignable_from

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

Checks assignment from the right operand to the left. The left operand must be an lvalue reference and assignment must return that same reference type.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
inline constexpr bool assignable_from = __assignable_from_impl<Lhs, Rhs>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
concept assignable_from = is_lvalue_reference_v<Lhs> &&
    common_reference_with<__make_const_lvalue_ref<Lhs>, __make_const_lvalue_ref<Rhs>> && requires(Lhs lhs, Rhs&& rhs) {
        { lhs = ::asc::std::forward<Rhs>(rhs) } -> same_as<Lhs>;
    };
}
```

Lhs is the reference type of the assignment target. Rhs is the type of the source expression.

## Constraints

- Lhs must be an lvalue reference; the const lvalue references of the underlying objects on both sides must have a compatible common reference, and lhs=`forward<Rhs>(rhs)` must be valid with the result type being exactly Lhs.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Assignment from short into an int lvalue returns int&. A const int reference cannot receive the new value, and plain int is not an lvalue reference. Expected output: `[1, 0, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_assignable_from(__gm__ int* out)
{
    out[0] = s::assignable_from<int&, short>;
    out[1] = s::assignable_from<const int&, int>;
    out[2] = s::assignable_from<int, int>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
