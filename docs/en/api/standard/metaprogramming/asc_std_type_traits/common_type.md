# asc::std::common_type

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

`asc::std::common_type` computes the common value type of a group of types.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
namespace asc::std {
template<class... Types>
struct common_type;
} // namespace asc::std
```

## Constraints

- The result is determined by the common type rules such as type decay and the conditional expression, and the multi-argument form merges pairwise; when no common type is available, `type` is not provided. The additional const-reference deduction path is enabled according to the current language mode.

## Example

### SIMT programming: Promote mixed inputs for accumulation

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes their sum.

```cpp
#include <asc/std/type_traits>

namespace traits_common_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Acc = typename asc::std::common_type<short, T>::type;
    return static_cast<Acc>(static_cast<short>(x)) + y;
}
}

__global__ void run_common_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_common_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
