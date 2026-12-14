# asc::std::llrintf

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

`asc::std::llrintf` rounds according to the current rounding mode and returns long long; the applicable device-side scope is governed by the float and execution-location constraints on this page.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long long llrintf(
    float value) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value to be rounded according to the current rounding mode and converted to long long (dimensionless). |

## Return Value

The return type is determined per prototype (`long long`). Converts to long long according to the current rounding direction.

## Constraints

- When the input is NaN or infinity, or the rounded result is outside the range representable by the returned integer type, there is no portable numeric result; the specific value and floating-point exceptions are determined by the Host or Device backend, and a fixed integer sentinel must not be relied upon.

- Provides the float overload and the standard *f aliases; the underlying capability is provided by the Ascend C development suite.

## Example

### SIMT programming: Compute sample clock ticks under the current rounding direction

Each SIMT thread processes one record. Example input [-1.25, 0, 2.75] yields approximately [-1, 0, 3]. The example uses round-to-nearest.

```cpp
#include <asc/std/cmath>

__global__ void calculate_llrintf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::llrintf(x));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
