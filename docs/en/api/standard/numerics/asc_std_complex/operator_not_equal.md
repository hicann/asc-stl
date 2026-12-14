# asc::std::operator!= (complex)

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

Equality compares the real part and the imaginary part; when comparing with a scalar, the scalar is treated as a complex number with a zero imaginary part. Inequality is the negation of equality.

## Function Prototype

The following declarations apply to C++17 and C++20:

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const complex<T>& left, const complex<T>& right) noexcept;
}
```

The following additional declarations are provided only in C++17:

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const complex<T>& left, const T& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const T& left, const complex<T>& right) noexcept;
}
```

C++20 reversed or inequality comparison expressions are obtained through the language's operator rewriting rules; do not equate expression availability with the existence of an explicit function declaration of the same name.

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the comparison; the comparison does not modify it. |
| `right` | Input | Right operand of the comparison; the comparison does not modify it. |

`T` is the complex element type supported by this product.

## Return Value

Returns `bool`: `true` when the comparison relation holds, `false` otherwise.

## Constraints

- Complex computation currently supports `float`.
- No dynamic allocation is performed; NaN components follow the floating-point comparison rules.

## Example

### SIMT programming: Detect changed reference values

Each SIMT thread reads one two-float record and writes a real result. The reference value is 1+i.

```cpp
#include <asc/std/complex>

__global__ void operator_not_equal_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const Complex adjusted(x != reference ? 1.0f : 0.0f);
    output[i] = adjusted.real();
}
```

### SIMD programming: Detect changed reference values and scale a channel

Each channel has an I/Q calibration descriptor. Compute a real in-phase gain using the reference 1+i, then scale eight contiguous real samples with one vector multiply.

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_operator_not_equal_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void operator_not_equal_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const Complex adjusted(x != reference ? 1.0f : 0.0f);
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_operator_not_equal_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related Comparison Interfaces

The other type overloads formerly on the mixed page are now documented respectively in: [variant](../../utilities/asc_std_variant/operator_not_equal.md), [array](../../containers/asc_std_array/operator_not_equal.md), [string_view](../../strings/asc_std_string_view/operator_not_equal.md), [optional](../../utilities/asc_std_optional/operator_not_equal.md), [scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_not_equal.md), [philox_engine](../asc_std_random/philox_engine_operator_not_equal.md), [uniform_real_distribution](../asc_std_random/uniform_real_distribution_operator_not_equal.md), [uniform_real_distribution_param_type](../asc_std_random/uniform_real_distribution_param_type_operator_not_equal.md).
