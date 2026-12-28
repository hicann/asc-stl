# asc::std::lerp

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

`asc::std::lerp` computes a linear interpolation or extrapolation between two endpoints.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

The standard library introduced `lerp` in C++20. ASC-STL also provides these constexpr overloads in C++17. Execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float lerp(float a, float b, float t) noexcept;
}
```

Available locations: Host, AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
[[nodiscard]] constexpr double lerp(double a, double b, double t) noexcept;
}
```

Available locations: Host.

### Prototype 3

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double lerp(long double a, long double b, long double t) noexcept;
}
```

Available locations: Host with `long double` support enabled.

### Prototype 4

```cpp
namespace asc::std {
template <class X, class Y, class T,
    enable_if_t<is_arithmetic_v<X> && is_arithmetic_v<Y> && is_arithmetic_v<T>, int> = 0>
[[nodiscard]] constexpr auto lerp(X a, Y b, T t) noexcept;
}
```

Available locations: Host.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `X` | Arithmetic type of `a`. |
| `Y` | Arithmetic type of `b`. |
| `T` | Arithmetic type of `t`. |

The unnamed default template parameter selects an overload. Callers can omit it.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `a` | Input | Starting value of the linear interpolation (dimensionless). |
| `b` | Input | End value of the linear interpolation (dimensionless). |
| `t` | Input | Interpolation weight (dimensionless); mathematically a + t * (b - a), and the implementation avoids overflow of the difference of large values with opposite signs within a finite interval; returns b when t = 1, and values outside [0, 1] are allowed for extrapolation. |

## Return Value

Returns the interpolated value. Non-template overloads return the endpoint type.

The Host arithmetic template treats integers as `double`. It computes and returns the result in `long double` if any operand has that type, in `double` for other calls containing an integer or `double`, and in `float` otherwise.

## Constraints

- Finite endpoints and a weight in [0, 1] produce a finite result that preserves endpoints and monotonicity. Extrapolation may overflow.
- Wide overloads require pure Host compilation. Device compilation rejects arithmetic calls that require `double` or `long double`. If single precision is sufficient in pure SIMT, explicitly cast the numeric operands to `float`.

## Example

### SIMT programming: Compute linear interpolation between sample endpoints

Each SIMT thread processes one record. Example input [0, 2, 4] with second inputs [−1, 2, 1] yields approximately [-0.25, 2, 3.25].

```cpp
#include <asc/std/cmath>

__global__ void calculate_lerp(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::lerp(x,y,T(0.25)));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
