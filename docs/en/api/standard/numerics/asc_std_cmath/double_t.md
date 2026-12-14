# asc::std::double_t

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

`asc::std::double_t` designates the evaluation type of floating-point expressions and does not extend the precision of device-side math functions in this release.

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Declaration

```cpp
namespace asc::std {
using double_t = double;
} // namespace asc::std
```

## Constraints

- Provides the float function overloads, evaluation-type aliases, comparison functions, nanf, and classification macros.

## Example

### SIMT programming: Compute sign masks for imported coefficients

Each SIMT thread processes one record. Example input [-1, -0, 3] yields approximately [1, 1, 0]. The sample reconstructs a binary64 sign encoding to preserve negative zero during transport.

```cpp
#include <asc/std/cmath>
#include <asc/std/bit>

__global__ void calculate_double_t(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const auto bits = static_cast<unsigned long long>(asc::std::bit_cast<unsigned>(x) >> 31) << 63;
    output[i] = static_cast<T>(asc::std::signbit(asc::std::bit_cast<asc::std::double_t>(bits)));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
