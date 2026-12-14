# asc::std::assignable_from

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

Checks assignment from the right operand to the left. The left operand must be an lvalue reference and assignment must return that same reference type.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
inline constexpr bool assignable_from = __assignable_from_impl<Lhs, Rhs>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
concept assignable_from = is_lvalue_reference_v<Lhs> &&
    common_reference_with<__make_const_lvalue_ref<Lhs>, __make_const_lvalue_ref<Rhs>> && requires(Lhs lhs, Rhs&& rhs) {
        { lhs = ::asc::std::forward<Rhs>(rhs) } -> same_as<Lhs>;
    };
}
```

Lhs is the reference type of the assignment target. Rhs is the type of the source expression.

## Constraints

- Lhs must be an lvalue reference; the const lvalue references of the underlying objects on both sides must have a compatible common reference, and lhs=`forward<Rhs>(rhs)` must be valid with the result type being exactly Lhs.

## Example

### SIMT programming: Load narrow samples before scaling

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record. All compact values in the example fit in short.

```cpp
#include <asc/std/concepts>

namespace concept_assignable_from {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::assignable_from<T&, short>);
    T value{};
    value = static_cast<short>(x);
    return value;
}
}

__global__ void apply_assignable_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_assignable_from::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
