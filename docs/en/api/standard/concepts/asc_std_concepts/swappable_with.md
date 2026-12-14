# asc::std::swappable_with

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

Tests swaps between two types in both argument orders and swaps of each type with itself.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool swappable_with = __swappable_with_impl<T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T, class U>
concept swappable_with = common_reference_with<T, U> && requires(T&& left, U&& right) {
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<T>(left), ::asc::std::forward<T>(left));
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<U>(right), ::asc::std::forward<U>(right));
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<T>(left), ::asc::std::forward<U>(right));
    ::asc::std::ranges::__swap_cpo{}(
        ::asc::std::forward<U>(right), ::asc::std::forward<T>(left));
};
}
```

T and U are the two types being checked together. Each may carry const, volatile or reference qualifiers.

## Constraints

- T and U have a compatible common reference, and ranges::swap is callable for all four forwarding combinations T/T, U/U, T/U, and U/T.

## Example

### SIMT programming: Align adjacent upper endpoints

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_swappable_with {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::swappable_with<T&, T&>);
    if (x < y) {
        asc::std::ranges::swap(x, y);
    }
    return x;
}
}

__global__ void apply_swappable_with(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_swappable_with::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
