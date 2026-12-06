# asc::std::semiregular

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

Tests default construction, copying, moving and swapping, without requiring equality comparison.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool semiregular = copyable<T> && default_initializable<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept semiregular = copyable<T> && default_initializable<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- T satisfies both `copyable<T>` and `default_initializable<T>`.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Record and int both support default initialization and copying. Count requires an int constructor argument and fails default initialization. Record needs no equality operation for this check. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };
struct Count { CANN_ASC_STL_API explicit Count(int); };

extern "C" __global__ __vector__ void example_concepts_semiregular(__gm__ int* out)
{
    out[0] = s::semiregular<Record>;
    out[1] = s::semiregular<Count>;
    out[2] = s::semiregular<int>;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
