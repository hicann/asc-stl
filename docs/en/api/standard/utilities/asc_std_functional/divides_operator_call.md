# asc::std::divides::`operator()`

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

`asc::std::divides::operator()` performs the corresponding arithmetic operation on the operands according to the function object's name.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Function Prototype

Member of: [`asc::std::divides`](divides.md).

### Prototype 1: Typed form

```cpp
// Declared inside divides<T> (T is not void); T is provided by the enclosing class.
[[nodiscard]] constexpr T operator()(const T& x, const T& y) const;
```

### Prototype 2: Transparent specialization

```cpp
// Declared inside divides<void>; the template arguments are deduced at the call.
template <class T1, class T2>
[[nodiscard]] constexpr auto operator()(T1&& x, T2&& y) const noexcept(noexcept(::asc::std::forward<T1>(x) / ::asc::std::forward<T2>(y))) -> decltype(::asc::std::forward<T1>(x) / ::asc::std::forward<T2>(y));
```

## Parameters

### Parameters of Prototype 1

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | The left operand of the current operation, read through a const reference. |
| `y` | Input | The right operand of the current operation, read through a const reference. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T1` | The deduced type of the left operand; the forwarding reference preserves the cv-qualification and value category of the input. |
| `T2` | The deduced type of the right operand; the forwarding reference preserves the cv-qualification and value category of the input. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | The left operand; forwarded to the operation expression with its original value category. |
| `y` | Input | The right operand; forwarded to the operation expression with its original value category. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | Returns the result of evaluating `x / y` with the specified type. |
| Prototype 2 | The expression type specified by the prototype's trailing return type | Returns the result of the same operation expression after forwarding; the type is determined by the `decltype` in the prototype. |

## Constraints

- The operands must support the operation expression in the prototype, and the result of Prototype 1 must also be convertible to its return type.
- The transparent form allows the two sides to have different types; this form is available only when the operation expression is valid.
- For integer division, the divisor must be non-zero and the quotient must be representable; dividing the signed minimum value by `-1` does not satisfy this condition.
- The `noexcept` of the transparent form matches the corresponding operation expression; the typed form currently declares no `noexcept`. Calls on the device side additionally require the corresponding operation to be usable at that execution location.

## Example

### SIMT programming: Normalize counts by window widths

Apply the function object independently to each sample. Emit the reserved invalid value zero for a zero divisor. Inputs and parameters have absolute values no greater than 32767 in this example.

```cpp
#include <asc/std/functional>

namespace functional_divides_operator_call {
CANN_ASC_STL_API int apply(int x, int y)
{
    return y == 0 ? 0 : asc::std::divides<int>{}(x, y);
}
}

__global__ void apply_divides_operator_call(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_divides_operator_call::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [`asc::std::divides`](divides.md)
- [API list for this header](asc_std_functional.md)
