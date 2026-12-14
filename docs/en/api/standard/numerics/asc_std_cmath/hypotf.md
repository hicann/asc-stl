# asc::std::hypotf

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

`asc::std::hypotf` computes the square root of the sum of squares; on the device side, the applicable scope is subject to the float and execution-location constraints on this page.

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float hypotf(
    float x, float y) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

### Prototype 2

```cpp
namespace asc::std {
[[nodiscard]] constexpr float hypotf(
    float x, float y, float z) noexcept;
}
```

Available locations: Host, AI Core SIMT programming. The following constexpr applies to Host; the Device declaration is not constexpr and the call is executed at run time.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | Edge length (dimensionless) in the x direction for computing the three-dimensional hypotenuse sqrt(x^2 + y^2 + z^2). |
| `y` | Input | Edge length (dimensionless) in the y direction for computing the three-dimensional hypotenuse sqrt(x^2 + y^2 + z^2). |
| `z` | Input | Edge length (dimensionless) in the z direction for computing the three-dimensional hypotenuse sqrt(x^2 + y^2 + z^2). |

## Return Value

The return type is determined per prototype (`float`). Returns the square root of the sum of the squares of the inputs.

## Constraints

- Maintains the mathematical domain and pointer validity requirements in the parameters description; availability and language conditions are determined per prototype.

## Example

### SIMT programming: Compute two-dimensional gradient magnitudes

Each SIMT thread processes one record. Example input [0, 3, 4] with second inputs [−1, 2, 1] yields approximately [1, 3.6056, 4.1231].

```cpp
#include <asc/std/cmath>

__global__ void calculate_hypotf(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::hypotf(x,y));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
