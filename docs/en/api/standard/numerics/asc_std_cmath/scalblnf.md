# asc::std::scalblnf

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

`asc::std::scalblnf` scales a floating-point value by a binary exponent represented as a long integer; the applicable device-side scope is governed by the float and execution-location constraints on this page.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float scalblnf(
    float value, long exponent) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Floating-point value (dimensionless) to be scaled by an integer power of FLT_RADIX (which is 2). |
| `exponent` | Input | Floating-point value (dimensionless) to be scaled by an integer power of FLT_RADIX (which is 2). |

## Return Value

The return type is determined per prototype (`float`). Returns the input multiplied by the floating-point radix raised to the power exponent, with the exponent passed as long.

## Constraints

- Provides the float overload and the standard *f aliases, with the underlying capability provided by the Ascend C development suite.

## Example

### SIMT programming: Compute channel gains reconstructed from mantissas

Each SIMT thread processes one record. Example input [-1, 0, 2.5] yields approximately [-4, 0, 10].

```cpp
#include <asc/std/cmath>

__global__ void calculate_scalblnf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::scalblnf(x,2L));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
