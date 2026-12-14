# asc::std::convertible_to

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

Checks whether the source type supports both implicit and explicit conversion to the target type. The two conversions must produce equivalent values.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class From, class To>
inline constexpr bool convertible_to = __convertible_to_impl<From, To>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class From, class To>
concept convertible_to = is_convertible_v<From, To> && requires { static_cast<To>(::asc::std::declval<From>()); };
}
```

From is the source expression type. To is the destination type. Their order determines the direction of conversion.

## Constraints

- From is implicitly convertible to To and `static_cast<To>`(`declval<From>`()) is valid; the corresponding explicit and implicit conversions must also satisfy consistent value semantics.

## Example

### SIMT programming: Promote unpacked narrow samples

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record. All compact values in the example fit in short.

```cpp
#include <asc/std/concepts>

namespace concept_convertible_to {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::convertible_to<short, T>);
    const short unpacked = static_cast<short>(x);
    return static_cast<T>(unpacked);
}
}

__global__ void apply_convertible_to(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_convertible_to::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
