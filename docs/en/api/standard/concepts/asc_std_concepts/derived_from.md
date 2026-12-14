# asc::std::derived_from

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

Tests whether the first class is the base class itself or derives from it publicly and unambiguously.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Derived, class Base>
inline constexpr bool derived_from = __derived_from_impl<Derived, Base>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Derived, class Base>
concept derived_from = is_base_of_v<Base, Derived> && is_convertible_v<const volatile Derived*, const volatile Base*>;
}
```

The first argument, Derived, is the candidate derived class. The second, Base, is the candidate base class.

## Constraints

- `is_base_of_v<Base, Derived>` and `is_convertible_v<const volatile Derived*, const volatile Base*>` must both hold; different class types require public and unambiguous inheritance. The same non-union class type can satisfy this condition, while ordinary integer types do not satisfy it even when identical.

## Example

### SIMT programming: Read channel bias through common metadata

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_derived_from {
struct BaseWeights { int value; };
struct KernelWeights : BaseWeights {
    CANN_ASC_STL_API explicit KernelWeights(int bias) : BaseWeights{bias} {}
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::derived_from<KernelWeights, BaseWeights>);
    KernelWeights weights{x};
    const BaseWeights& base = weights;
    return base.value + y;
}
}

__global__ void apply_derived_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_derived_from::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
