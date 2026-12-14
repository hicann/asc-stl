# asc::std::false_type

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

`asc::std::false_type` represents the compile-time false value type.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
namespace asc::std {
using false_type = integral_constant<bool, false>;
}  // namespace asc::std
```

## Constraints

- This name is a type alias for `integral_constant<bool, false>`; the members of the constant wrapper can be accessed through that type, and `value` is `false`.

## Example

### SIMT programming: Select bias fusion at compile time

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_false_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using UseBias = asc::std::false_type;
    if constexpr (UseBias::value) {
        return x + y;
    }
    return x;
}
}

__global__ void run_false_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_false_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
