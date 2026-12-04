# asc::std::predicate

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

Tests whether the callable accepts the argument types and returns a result usable as a Boolean condition.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool predicate = __predicate_impl<Fn, void, Args...>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept predicate = regular_invocable<Fn, Args...> && __boolean_testable<invoke_result_t<Fn, Args...>>;
}
```

Fn is the candidate callable type. Args... gives its argument types. Its result must be usable as a Boolean condition.

## Constraints

- Fn must satisfy regular_invocable<Fn,Args...>; the invocation result is implicitly convertible to bool, and the logical negation result is also consistently boolean-testable.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. IsPositive returns bool for an int. Sink accepts an int but returns void, which cannot be tested as true or false. Passing int* also makes the IsPositive call invalid. Expected output: `[1, 0, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};
struct Sink { CANN_ASC_STL_API void operator()(int) const; };

extern "C" __global__ __vector__ void example_concepts_predicate(__gm__ int* out)
{
    out[0] = s::predicate<IsPositive, int>;
    out[1] = s::predicate<Sink, int>;
    out[2] = s::predicate<IsPositive, int*>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
