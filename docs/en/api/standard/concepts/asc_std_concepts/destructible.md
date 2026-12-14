# asc::std::destructible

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

Tests whether an object of the type can be destroyed without throwing.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool destructible = is_nothrow_destructible_v<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept destructible = is_nothrow_destructible_v<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- `is_nothrow_destructible_v<T>` is true, requiring that the object can end its lifetime with a destructor operation that does not throw.

## Example

### SIMT programming: Constrain the lifetime of a local candidate

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_destructible {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::destructible<T>);
    T local(x);
    return local < y ? local : y;
}
}

__global__ void apply_destructible(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_destructible::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
