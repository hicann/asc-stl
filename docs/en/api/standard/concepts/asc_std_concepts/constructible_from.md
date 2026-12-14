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

### SIMT programming: Construct sample indices

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record. All compact values in the example fit in short.

```cpp
#include <asc/std/concepts>

namespace concept_constructible_from {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::constructible_from<T, short>);
    return T(static_cast<short>(x));
}
}

__global__ void apply_constructible_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_constructible_from::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
