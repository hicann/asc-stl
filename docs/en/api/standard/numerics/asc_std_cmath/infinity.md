# INFINITY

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

`INFINITY` provides the positive infinity constant of type float (macro).

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Declaration

```cpp
#define INFINITY (__builtin_huge_valf())
```

This macro produces positive `float` infinity; when a system header already provides the macro, the system definition is kept.

## Constraints

- Provides the float function overloads, evaluation-type aliases, comparison functions, nanf, and classification macros.

## Example

### SIMT programming: Compute missing normalized-result markers

Each SIMT thread processes one record. Example input [0, 2, 4] yields approximately [1, 0, 0].

```cpp
#include <asc/std/cmath>

__global__ void calculate_infinity(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T normalized = x == T(0) ? INFINITY : T(1) / x;
    output[i] = static_cast<T>(asc::std::isinf(normalized));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
