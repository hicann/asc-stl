# asc::std::regular_invocable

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

Tests the call for the supplied argument types. Equal inputs must yield equivalent results and the call must leave the callable and its arguments unchanged.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool regular_invocable = invocable<Fn, Args...>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept regular_invocable = invocable<Fn, Args...>;
}
```

Fn is the callable type and Args... gives the argument types in order. Equal inputs must give equal results, and the call must preserve the callable and its arguments.

## Constraints

- The syntactic determination is the same as invocable; it additionally requires that invocations preserve equality and do not modify the function object or the arguments. These semantic requirements are not automatically verified by the concept value alone.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. IsPositive reads its input and returns the same result for equal inputs. Int and short are accepted, but int* is not. The compiler checks the call expression. The callable must also preserve its arguments and its own state. Advance passes the compile-time call check. It changes the argument from 1 to 2, violating the semantic requirement to preserve it. Expected output: `[1, 0, 1, 1, 2]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};

struct Advance { CANN_ASC_STL_API int operator()(int& v) const { return ++v; } };

extern "C" __global__ __vector__ void example_concepts_regular_invocable(__gm__ int* out)
{
    out[0] = s::regular_invocable<IsPositive, int>;
    out[1] = s::regular_invocable<IsPositive, int*>;
    out[2] = s::regular_invocable<IsPositive, short>;
    int value = 1;
    out[3] = s::regular_invocable<Advance, int&>;
    Advance{}(value);
    out[4] = value;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
