# asc::std::is_bind_expression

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

Header: `<asc/std/functional>`.

`asc::std::is_bind_expression` recognizes bind expressions or argument placeholders at compile time.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

```cpp
namespace asc::std {
template<class T> struct is_bind_expression;
} // namespace asc::std
```

## Constraints

- Standard callable objects and member pointer forms are supported.

## Example

### SIMT programming: Bind the channel calibration parameter

Bind the channel bias to an addition and supply the sample at invocation time.

```cpp
#include <asc/std/functional>

namespace functional_is_bind_expression {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind(asc::std::plus<int>{}, asc::std::placeholders::_1, y);
    static_assert(asc::std::is_bind_expression<decltype(add_bias)>::value);
    return add_bias(x);
}
}

__global__ void apply_is_bind_expression(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_is_bind_expression::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
