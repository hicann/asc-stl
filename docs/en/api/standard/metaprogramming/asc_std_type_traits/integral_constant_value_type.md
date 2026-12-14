# asc::std::integral_constant::value_type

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

`asc::std::integral_constant::value_type` equals the template parameter `T` and denotes the type of the compile-time constant held by this specialization.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

Member of: [`asc::std::integral_constant`](integral_constant.md).

```cpp
// Excerpt of the declaration inside asc::std::integral_constant; template parameters and other members are provided by the owning class.
using value_type = T;
```

## Constraints

- `value_type` equals the template parameter `T` of the current specialization and can be used to interpret `value` and the return type of the call operator.

## Example

### SIMT programming: Flatten fixed-width descriptor indices

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_integral_constant_value_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Width = asc::std::integral_constant<unsigned, 4>;
    Width::value_type offset = 4 * static_cast<unsigned>(x);
    return static_cast<T>(offset) + y;
}
}

__global__ void run_integral_constant_value_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_integral_constant_value_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::integral_constant`](integral_constant.md)
- [API list for this header](asc_std_type_traits.md)
