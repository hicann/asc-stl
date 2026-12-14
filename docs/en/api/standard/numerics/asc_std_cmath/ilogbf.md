# asc::std::ilogbf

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

`asc::std::ilogbf` returns the integer representation of the binary exponent of a floating-point value; on the device side, the applicable scope is subject to the float and execution-location constraints on this page.

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr int ilogbf(
    float value) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value (dimensionless) whose normalized base-2 exponent is to be extracted; special values such as ±0, ±inf, and NaN return the agreed constants (for example FP_ILOGB0 and FP_ILOGBNAN). |

## Return Value

The return type is determined per prototype (`int`). Returns the exponent as an int; zero and NaN use FP_ILOGB0 and FP_ILOGBNAN respectively.

## Constraints

- Provides the float overload and the standard *f aliases; the underlying capability is provided by the Ascend C development kit.

## Example

### SIMT programming: Compute binary exponents of nonzero magnitudes

Each SIMT thread processes one record. Example input [0.5, 1, 8] yields approximately [-1, 0, 3].

```cpp
#include <asc/std/cmath>

__global__ void calculate_ilogbf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::ilogbf(x));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
