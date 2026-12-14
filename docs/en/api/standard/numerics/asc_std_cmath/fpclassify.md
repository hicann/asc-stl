# asc::std::fpclassify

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

`asc::std::fpclassify` determines whether a floating-point value is zero, subnormal, normal, infinity, or NaN; on the device side, the applicable scope is subject to the float and execution-location constraints on this page.

The query interface can be used at the execution locations stated per prototype; the concrete scalar type must still be supported by the target.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(float x) noexcept;
}
```

Available locations: Host, AI Core SIMD programming, AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(double x) noexcept;
}
```

Available locations: Host, AI Core SIMD programming, AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(long double x) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

### Prototype 4

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr int fpclassify(Tp x) noexcept;
}
```

Available locations: Host, AI Core SIMD programming, AI Core SIMT programming. Extended floating-point templates participate only when the corresponding type is available; the execution locations of classification and sign queries follow this prototype.

### Prototype 5

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr int fpclassify(Tp x) noexcept;
}
```

Available locations: Host, AI Core SIMD programming, AI Core SIMT programming.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Tp` | Numeric type; must satisfy the integer, floating-point, or mixed arithmetic selection conditions in the corresponding prototype. |

The unnamed default int template parameter is used for overload selection; the caller does not need to provide it.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | Input value (dimensionless) to be classified as one of FP_NAN, FP_INFINITE, FP_NORMAL, FP_SUBNORMAL, or FP_ZERO. |

## Return Value

The return type is determined per prototype (`int`). Returns the classification constant FP_NAN, FP_INFINITE, FP_NORMAL, FP_SUBNORMAL, or FP_ZERO.

## Constraints

- Whether an extended type can be instantiated depends on target type support; ordinary transcendental functions are computed in float and converted back to the original format, and the rules for integer rounding and adjacent values are given in the dedicated notes on this page.

- Provides the float function overloads, evaluation-type aliases, comparison functions, nanf, and classification macros.

## Example

### SIMT programming: Compute classification masks for imported floating-point payloads

Each SIMT thread processes one record. Example input [0, +∞, NaN, 2, 1.4013e-45] yields approximately [0, 0, 0, 1, 0].

```cpp
#include <asc/std/cmath>

__global__ void calculate_fpclassify(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::fpclassify(x) == FP_NORMAL);
}
```

### SIMD programming: Calibrate a contiguous channel tile

Each vector core reads one channel coefficient and classifies its value or sign in control code. Apply the resulting gain to eight contiguous floats.

```cpp
#include <asc/std/cmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_fpclassify_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_fpclassify_gain(__gm__ float* input, __gm__ float* scales,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float scale = scales[tile];
    const float gain = asc::std::fpclassify(scale) == FP_NORMAL ? scale : 0.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_fpclassify_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
