# asc::std::imag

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

`asc::std::imag` returns the imaginary part of a complex number.

Standard semantics reference: [cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex).

## Function Prototype

### Prototype 1: Complex Input

```cpp
namespace asc::std {
template<class T> constexpr T imag(const complex<T>& value) noexcept;
} // namespace asc::std
```

### Prototype 2: Integer Input

```cpp
namespace asc::std {
template<class T, enable_if_t<is_integral_v<T>, int> = 0>
constexpr double imag(T value) noexcept;
} // namespace asc::std
```

### Prototype 3: Floating-Point Input

```cpp
namespace asc::std {
template<class T, enable_if_t<is_floating_point_v<T>, int> = 0>
constexpr T imag(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Component type of the complex input; currently must be `float`; for scalar inputs, respectively a type satisfying `is_integral_v<T>` or `is_floating_point_v<T>`. |

The unnamed template parameter defaults to 0 and selects the corresponding scalar overload; the caller does not need to provide it explicitly.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Complex or scalar value whose imaginary part is to be read; a scalar is treated as having an imaginary part of 0. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | Returns the imaginary part of the complex number, currently `float`. |
| Prototype 2 | `double` | Returns 0 of type `double`. |
| Prototype 3 | `T` | Returns 0 of the original floating-point type. |

## Constraints

- `asc::std::complex` currently supports only the `float` component type; this does not restrict the template parameter of the scalar overloads to `float` only.
- The scalar overloads are constrained by the integer and floating-point traits respectively; the concrete scalar type must still be supported by the target compilation mode.
- The listed overloads are all `constexpr` and declared `noexcept`, and do not modify the input object.

## Example

### SIMT programming: Extract the quadrature channel

Each SIMT thread reads one two-float record and writes a real result.

```cpp
#include <asc/std/complex>

__global__ void imag_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const Complex adjusted(asc::std::imag(x));
    output[i] = adjusted.real();
}
```

### SIMD programming: Extract the quadrature channel and scale a channel

Each channel has an I/Q calibration descriptor. Compute a real in-phase gain, then scale eight contiguous real samples with one vector multiply.

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_imag_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void imag_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex adjusted(asc::std::imag(x));
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_imag_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_complex.md)
