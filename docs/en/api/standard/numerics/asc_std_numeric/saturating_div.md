# asc::std::saturating_div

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

Header: `<asc/std/numeric>`.

`asc::std::saturating_div` computes the quotient of two integers of the same type; when the signed minimum value is divided by `-1`, it returns the maximum value of `T`.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T saturating_div(T left, T right) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The integer type participating in the saturating division. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left integer operand of the saturating division. |
| `right` | Input | The right integer operand of the saturating division. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | The integer result clamped to the boundaries of the target type. |

## Constraints

- The standard integer types `signed char`, `unsigned char`, `short`, `unsigned short`, `int`, `unsigned int`, `long`, `unsigned long`, `long long`, and `unsigned long long` can be used; `bool`, plain `char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`, and floating-point types are not accepted.
- When template arguments are not explicitly specified, the two inputs must deduce the same `T`; the integral promotion usually applied in arithmetic operations is not performed.
- Can be called in Host, AI Core SIMD programming, and AI Core SIMT programming; the interface is `constexpr` and does not throw.
- The divisor `right` must not be 0; saturation does not provide a valid result for division by zero.

## Example

### SIMT · Divide residuals by signed quantization scales

Each thread reads an 8-bit signed residual and a nonzero scale of the same type. Division truncates toward zero. The mathematical quotient of -128 and -1 is 128 and saturates to 127. Pairs (-128, -1), (-7, 2), (8, -2) and (0, 3) produce [127, -3, -4, 0].

Launch a one-dimensional grid with at least `count` threads. Use separate input and output buffers.

```cpp
#include <asc/std/numeric>

__global__ void rescale_residual(const signed char* input, signed char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::saturating_div(input[2 * i], input[2 * i + 1]);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
