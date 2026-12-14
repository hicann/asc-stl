# asc::std::gcd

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

`asc::std::gcd` computes the greatest common divisor of two integers.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class T, class U> constexpr common_type_t<T, U> gcd(T left, U right);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The integer type of the left operand; excludes bool. |
| `U` | The integer type of the right operand; excludes bool. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left integer operand for computing the greatest common divisor. |
| `right` | Input | The right integer operand for computing the greatest common divisor. |

## Return Value

| Return type | Description |
| --- | --- |
| `common_type_t<T, U>` | The computed greatest common divisor of the two integers. |

## Constraints

- The template parameters `T` and `U` must be integer types and not `bool`; otherwise a compile-time assertion is triggered.
- The absolute values of both parameters must be representable by the common result type `common_type_t<T, U>`; otherwise the result is undefined.

## Example

### SIMT · Reduce resampling ratios

Each thread reduces a pair of positive unsigned sampling rates by dividing both by their greatest common divisor. Rates (48000, 44100) and (30, 24) produce (160, 147) and (5, 4). Positive rates guarantee a nonzero divisor.

Launch a one-dimensional grid with at least `count` threads. Use separate input and output buffers.

```cpp
#include <asc/std/numeric>

__global__ void simplify_scale(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned in_rate = input[2 * i];
    const unsigned out_rate = input[2 * i + 1];
    const unsigned divisor = asc::std::gcd(in_rate, out_rate);
    output[2 * i] = in_rate / divisor;
    output[2 * i + 1] = out_rate / divisor;
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
