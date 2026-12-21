# asc::std::modff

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

`asc::std::modff` decomposes a floating-point value into integer and fractional parts; the applicable device-side scope is governed by the float and execution-location constraints on this page.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float modff(
    float value, float* integer_part) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value to be split into integer and fractional parts (dimensionless). |
| `integer_part` | Output | Valid storage of the same type that receives the integer part. |

## Return Value

The return type is determined per prototype (`float`). Returns the fractional part and writes the integer part with the same sign.

## Constraints

- The output pointer must refer to writable storage. Host assertions diagnose null output pointers.
- Provides the float overload and the standard *f aliases; the underlying capability is provided by the Ascend C development suite.

## Example

### SIMT programming: Compute fractional offsets for interpolation

Each SIMT thread processes one record. Example input [-1.25, 0.5, 2] yields approximately [-0.25, 0.5, 0].

```cpp
#include <asc/std/cmath>

__global__ void calculate_modff(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    T whole;
    output[i] = static_cast<T>(asc::std::modff(x,&whole));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
