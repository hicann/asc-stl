# asc::std::invocable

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

Tests whether a function, callable object or member pointer can be invoked with the given argument types.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool invocable = is_invocable_v<Fn, Args...>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept invocable = requires(Fn&& function, Args&&... arguments) {
    ::asc::std::invoke(::asc::std::forward<Fn>(function), ::asc::std::forward<Args>(arguments)...);
};
}
```

Fn may be a function, a function object or a member pointer. Args... lists zero or more argument types in call order.

## Constraints

- Calling the forwarded Fn with Args... according to the INVOKE rules is valid, supporting ordinary callable objects as well as pointer-to-member calls that follow the rules.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. IsPositive accepts an int but not an int pointer. A data-member pointer and a Record lvalue also form a valid invoke expression, which explains the third true result. Binary is a function pointer taking int and const int*. Its two-argument call is valid. A call with no arguments is invalid. Expected output: `[1, 0, 1, 1, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};
struct Record { int id; };

using Binary = int (*)(int, const int*);

extern "C" __global__ __vector__ void example_concepts_invocable(__gm__ int* out)
{
    out[0] = s::invocable<IsPositive, int>;
    out[1] = s::invocable<IsPositive, int*>;
    out[2] = s::invocable<int Record::*, Record&>;
    out[3] = s::invocable<Binary, int, const int*>;
    out[4] = s::invocable<Binary>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
