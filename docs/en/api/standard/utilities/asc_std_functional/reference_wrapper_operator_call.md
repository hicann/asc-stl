# asc::std::reference_wrapper::`operator()`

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

`asc::std::reference_wrapper::operator()` processes the current object and the operands according to the operator rules available for `reference_wrapper`.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Function Prototype

Member of: [`asc::std::reference_wrapper`](reference_wrapper.md).

```cpp
// Excerpt of the declaration inside asc::std::reference_wrapper; the template parameters and other members are provided by the enclosing class.
template<class ...ArgTypes> constexpr invoke_result_t<type&, ArgTypes...> operator()(ArgTypes&&... args) const noexcept(is_nothrow_invocable_v<T&, ArgTypes...>);
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ArgTypes` | List of argument types forwarded to the wrapped callable object. |

## Return Value

| Return type | Description |
| --- | --- |
| `invoke_result_t<type &, ArgTypes...>` | Returns the result of invoking the function object with the selected arguments. |

## Constraints

- Standard callable objects and pointer-to-member forms are supported.

## Example

### SIMT programming: Borrow local calibration state

The wrapper borrows data local to the current thread. The referent lives for every use of the wrapper.

```cpp
#include <asc/std/functional>

namespace functional_reference_wrapper_operator_call {
struct Center {
    int bias;
    CANN_ASC_STL_API int operator()(int x) const { return x - bias; }
};

CANN_ASC_STL_API int apply(int x, int y)
{
    const Center operation{y};
    const auto borrowed = asc::std::cref(operation);
    return borrowed(x);
}
}

__global__ void apply_reference_wrapper_operator_call(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_reference_wrapper_operator_call::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [`asc::std::reference_wrapper`](reference_wrapper.md)
- [API list for this header](asc_std_functional.md)
