# asc::std::default_initializable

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

Checks initialization without arguments, both with empty braces and with no initializer.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool default_initializable =
    constructible_from<T> && __brace_default_initializable<T> && __default_initializable<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept default_initializable = constructible_from<T> && requires { T{}; } && __default_initializable<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- T satisfies `constructible_from<T>`, T{} is valid, and default initialization of T with no arguments is valid; satisfying only zero-initialization or value-initialization is not sufficient.

## Example

### SIMT programming: Initialize a paired-input accumulator

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_default_initializable {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::default_initializable<T>);
    T sum{};
    sum += x;
    sum += y;
    return sum;
}
}

__global__ void apply_default_initializable(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_default_initializable::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
