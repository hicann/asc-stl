# asc::std::constructible_from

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

Checks whether the supplied argument types can construct an object whose destructor cannot throw.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class... Args>
inline constexpr bool constructible_from = destructible<T> && is_constructible_v<T, Args...>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class... Args>
concept constructible_from = destructible<T> && is_constructible_v<T, Args...>;
}
```

T is the target type. Args... lists zero or more constructor argument types in order.

## Constraints

- T satisfies destructible, and is_constructible_v<T,Args...> is true.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Direct construction accepts Count's explicit int constructor. Omitting the argument fails because Count has no default constructor. An int reference can be initialized from an int lvalue. Pair takes int followed by const int*. Supplying these argument types in order succeeds. Reversing them fails. Expected output: `[1, 0, 1, 1, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Count { CANN_ASC_STL_API explicit Count(int); };

struct Pair { CANN_ASC_STL_API Pair(int, const int*); };

extern "C" __global__ __vector__ void example_concepts_constructible_from(__gm__ int* out)
{
    out[0] = s::constructible_from<Count, int>;
    out[1] = s::constructible_from<Count>;
    out[2] = s::constructible_from<int&, int&>;
    out[3] = s::constructible_from<Pair, int, const int*>;
    out[4] = s::constructible_from<Pair, const int*, int>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
