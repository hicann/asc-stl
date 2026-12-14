# FP_ILOGBNAN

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

`FP_ILOGBNAN` is the standard failure value returned by `asc::std::ilogb` when it receives NaN.

This interface is available on Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Declaration

The concrete integer value of the macro is defined by the math implementation. Use the macro name to identify the corresponding NaN exponent result; do not rely on a fixed numeric value.

```cpp
#include <asc/std/cmath>

constexpr auto nan_exponent = FP_ILOGBNAN;
```

## Constraints

- Always defined once `<asc/std/cmath>` is included.
- The macro value is INT_MIN or INT_MAX, as determined by the current math implementation.

## Example

### SIMT programming: Compute exponent status masks for exceptional magnitudes

Each SIMT thread processes one record. Example input [NaN, 0.5, 8] yields approximately [-32, -1, 3].

```cpp
#include <asc/std/cmath>

__global__ void calculate_fp_ilogbnan(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const bool exceptional = asc::std::isnan(x);
    const int exponent_code = exceptional ? FP_ILOGBNAN : asc::std::ilogb(x);
    output[i] = static_cast<T>(exponent_code == FP_ILOGBNAN ? T(-32) : static_cast<T>(exponent_code));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
