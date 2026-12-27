# asc::std::isunordered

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

Header: `<asc/std/cmath>`.

`asc::std::isunordered` compares the input values by the floating-point comparison relation designated by the name, and follows the unordered rules for NaN.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] bool isunordered(float x, float y) noexcept;
}
```

Available locations: Host, AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template <class X, class Y, enable_if_t<__is_extended_arithmetic_v<X> && __is_extended_arithmetic_v<Y>, int> = 0>
[[nodiscard]] bool isunordered(X x, Y y) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. Only Host supports `long double`.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `X` | Arithmetic type of the left operand. |
| `Y` | Arithmetic type of the right operand. It may differ from `X`. |

The unnamed default template parameter selects the overload automatically.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | Left operand. |
| `y` | Input | Right operand. |

## Return Value

The return type is determined per prototype (`bool`). Returns true when at least one input is NaN.

## Constraints

- Two `float` arguments still select prototype 1. Prototype 2 compares at the common floating-point precision. Integers participate as `double`. On Host, a `long double` operand retains its wider precision.
- Pure SIMT accepts `float`, `double` and integers up to 64 bits. Available low-precision floating-point types convert to `float` first. Integer promotion rounds to nearest with ties to even.
- Positive and negative zero compare equal.

## Example

### SIMT programming: Compute unordered sample-pair masks

Each SIMT thread processes one record. Example input [-1, 2, NaN] with second inputs [−1, 2, 1] yields approximately [0, 0, 1].

```cpp
#include <asc/std/cmath>

__global__ void calculate_isunordered(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::isunordered(x,y));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
