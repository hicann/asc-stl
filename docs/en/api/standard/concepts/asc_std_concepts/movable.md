# asc::std::movable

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

Tests whether an object can be move-constructed, move-assigned and swapped with another object of the same type.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool movable = __movable_impl<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept movable = is_object_v<T> && move_constructible<T> && assignable_from<T&, T> && swappable<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- T must be an object type that satisfies `move_constructible<T>`, assignable_from<T&,T>, and `swappable<T>`.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Handle is an object that supports move construction, assignment and swapping, even though copying is deleted. Const int cannot be assigned, and int& is a reference rather than an object type. Expected output: `[1, 0, 0]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Handle {
    Handle() = default;
    Handle(Handle&&) = default;
    Handle& operator=(Handle&&) = default;
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

extern "C" __global__ __vector__ void example_concepts_movable(__gm__ int* out)
{
    out[0] = s::movable<Handle>;
    out[1] = s::movable<const int>;
    out[2] = s::movable<int&>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
