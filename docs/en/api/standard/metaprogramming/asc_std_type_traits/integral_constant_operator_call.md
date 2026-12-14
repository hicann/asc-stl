# asc::std::integral_constant::`operator()`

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

`asc::std::integral_constant::operator()` returns the compile-time constant held by this specialization by value.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Function Prototype

Member of: [`asc::std::integral_constant`](integral_constant.md).

```cpp
// Excerpt of the declaration inside asc::std::integral_constant; template parameters and other members are provided by the owning class.
constexpr value_type operator()() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `value_type` | Returns the value held by this compile-time constant wrapper. |

## Constraints

- The call takes no parameters, does not modify the object, and returns the template argument `V` by value as `value_type`; it can be used in constant expressions.

## Example

### SIMT programming: Flatten fixed-width descriptor indices

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_integral_constant_operator_call {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Width = asc::std::integral_constant<unsigned, 4>;
    return x * static_cast<T>(Width{}()) + y;
}
}

__global__ void run_integral_constant_operator_call(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_integral_constant_operator_call::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::integral_constant`](integral_constant.md)
- [API list for this header](asc_std_type_traits.md)
