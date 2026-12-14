# asc::std::norm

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

Header: `<asc/std/complex>`.

`asc::std::norm` returns the squared magnitude of a complex number.

Standard semantics reference: [cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class T> constexpr T norm(const complex<T>& value) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T norm(T value) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Component type of the complex operand; currently must be `float`. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Complex operand whose squared magnitude (real part squared plus imaginary part squared) is requested. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Value type of the real-number input; the return value is the square of that value. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Real-number input whose squared magnitude is requested (returns value * value). |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | Returns the squared magnitude of the complex number. |
| Prototype 2 | `T` | Returns the squared magnitude of the complex number. |

## Constraints

- The complex overload currently accepts only `complex<float>`; the scalar overload directly computes `value * value` and returns it as `T` without constructing a complex number.
- The scalar type must support that multiplication expression and the conversion of the result to `T`, and must satisfy the type capabilities of the target compilation mode.
- Both overloads are declared `noexcept`.

## Example

### SIMT programming: Extract complex power

Each SIMT thread reads one two-float record and writes a real result.

```cpp
#include <asc/std/complex>

__global__ void norm_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const Complex adjusted(asc::std::norm(x));
    output[i] = adjusted.real();
}
```

### SIMD programming: Extract complex power and scale a channel

Each channel has an I/Q calibration descriptor. Compute a real in-phase gain, then scale eight contiguous real samples with one vector multiply.

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_norm_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void norm_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex adjusted(asc::std::norm(x));
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_norm_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_complex.md)
