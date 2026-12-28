# asc::std::remquo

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

`asc::std::remquo` computes the IEEE remainder and writes the signed low bits of the quotient to caller-provided storage.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

These overloads are available in C++17 and later. The `constexpr` specifier applies only to Host declarations. Constant evaluation depends on compiler support. Execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float remquo(float x, float y, int* quotient) noexcept;
}
```

Available locations: Host, AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp remquo(Tp x, Tp y, int* quotient) noexcept;
}
```

Available locations: Host, AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
[[nodiscard]] double remquo(double x, double y, int* quotient) noexcept;
}
```

Available locations: Host.

### Prototype 4

```cpp
namespace asc::std {
[[nodiscard]] long double remquo(long double x, long double y, int* quotient) noexcept;
}
```

Available locations: Host with `long double` support enabled.

### Prototype 5

```cpp
namespace asc::std {
template <class X, class Y, enable_if_t<is_arithmetic_v<X> && is_arithmetic_v<Y>, int> = 0>
[[nodiscard]] auto remquo(X x, Y y, int* quotient) noexcept;
}
```

Available locations: Host.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Tp` | Extended floating-point type of both inputs. |
| `X` | Arithmetic type of `x`. |
| `Y` | Arithmetic type of `y`. |

The unnamed default template parameter selects an overload. Callers can omit it.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | Dividend of the IEEE remainder operation (dimensionless). |
| `y` | Input | Divisor of the IEEE remainder operation (dimensionless, must be non-zero; returns NaN when it is 0). |
| `quotient` | Output | Output pointer: writes the signed low-order bits of the quotient; at least 3 low-order bits are preserved, the exact number is determined by the backend, and the sign follows the quotient; the storage is provided by the caller. |

## Return Value

Returns `x − n × y`, where `n` is the nearest integer to `x / y`, with ties rounded to even. A zero remainder retains the sign of `x`. Matching floating-point operands yield the input type.

The Host arithmetic template treats integers as `double`. It computes and returns the result in `long double` if any operand has that type, in `double` for other calls containing an integer or `double`, and in `float` otherwise.

## Constraints

- `quotient` must point to a writable `int`. For valid results it receives the sign and at least three low bits of the quotient. Host assertions check for null pointers.
- Extended overloads participate only when the type is available. Matching low-precision inputs on SIMT use `float` arithmetic and convert the result back to the input type.
- Wide overloads require pure Host compilation. Device compilation rejects arithmetic calls that require `double` or `long double`. If single precision is sufficient in pure SIMT, explicitly cast the numeric operands to `float`.

## Example

### SIMT programming: Compute residuals about the nearest cycle

Each SIMT thread processes one record. Example input [-3.5, 0, 3.5] yields approximately [0.5, 0, -0.5].

```cpp
#include <asc/std/cmath>

__global__ void calculate_remquo(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    int quotient;
    output[i] = static_cast<T>(asc::std::remquo(x,T(2),&quotient));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
