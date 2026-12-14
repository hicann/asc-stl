# asc::std::disjunction_v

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

Header: `<asc/std/type_traits>`.

`asc::std::disjunction_v` performs short-circuit logical OR on a group of Boolean traits, providing the result as a bool variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class ...Args>
inline constexpr bool disjunction_v = disjunction<Args...>::value;
} // namespace asc::std
```

## Constraints

- This helper form uses the same type preconditions and decision rules as [`asc::std::disjunction`](disjunction.md); the result corresponds to the `value` of the trait class.

## Example

### SIMT programming: Constrain numeric types for residual processing

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual. The type requirement is checked at instantiation.

```cpp
#include <asc/std/type_traits>

namespace traits_disjunction_v {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    static_assert(asc::std::disjunction_v<asc::std::is_integral<T>, asc::std::is_floating_point<T>>);
    return x - y;
}
}

__global__ void run_disjunction_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_disjunction_v::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
