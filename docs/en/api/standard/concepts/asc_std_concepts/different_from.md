# asc::std::different_from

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

Tests whether two types differ after removing references and top-level const and volatile.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

T and U are the types to compare. This ASC-STL extension removes references and top-level qualifiers before testing for distinct types.

## Constraints

- After removing references and cv-qualifiers from the two types, they do not satisfy same_as; for example, int and const int& are not different underlying types.

## Example

### SIMT programming: Instantiate a narrow-format unpack path

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record. All compact values in the example fit in short.

```cpp
#include <asc/std/concepts>

namespace concept_different_from {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::different_from<short, T>);
    return static_cast<T>(static_cast<short>(x));
}
}

__global__ void apply_different_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_different_from::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
