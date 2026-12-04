# asc::std::totally_ordered_with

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

Tests equality and ordering across two types. The comparisons must agree with the ordering after conversion to their common reference.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool totally_ordered_with = __totally_ordered_with_impl<T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept totally_ordered_with = totally_ordered<T> && totally_ordered<U> &&
    common_reference_with<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>> &&
    totally_ordered<common_reference_t<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>>> &&
    equality_comparable_with<T, U> && __partially_ordered_with<T, U>;
}
```

T and U are the two types being checked together. Each may carry const, volatile or reference qualifiers.

## Constraints

- Each of the two types satisfies totally_ordered, they have a compatible common reference that satisfies total ordering, and cross-type equality as well as ordering comparisons in both directions are supported.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Int and short can be compared through a common numeric type. Record and int lack ordering comparisons in both directions. The final pair can be compared as long values. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };

extern "C" __global__ __vector__ void example_concepts_totally_ordered_with(__gm__ int* out)
{
    out[0] = s::totally_ordered_with<int, short>;
    out[1] = s::totally_ordered_with<int, Record>;
    out[2] = s::totally_ordered_with<const long&, long>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
