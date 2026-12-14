# asc::std::expf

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

`asc::std::expf` computes the natural exponential; on the device side, the applicable scope is subject to the float and execution-location constraints on this page.

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float expf(
    float value) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Exponent (dimensionless) of the natural base e; overflow returns +inf, Host underflow may produce subnormals, and SIMT may flush subnormal inputs and outputs to zero. |

## Return Value

The return type is determined per prototype (`float`). Returns the base-e exponential value.

## Constraints

- Host follows the subnormal behavior of the system math library; the AI Core SIMT programming backend may flush subnormal results to zero, so Host underflow boundaries must not be applied directly to device results.

## Example

### SIMT programming: Compute exponential weights of max-shifted logits

Each SIMT thread processes one record. Example input [-2, -1, 0] yields approximately [0.13534, 0.36788, 1].

```cpp
#include <asc/std/cmath>

__global__ void calculate_expf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::expf(x));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
