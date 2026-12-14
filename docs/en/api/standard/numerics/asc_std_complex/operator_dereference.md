# asc::std::operator*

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

`asc::std::operator*` performs complex multiplication: Prototype 1 multiplies two `complex<float>` values by the complex multiplication rule; Prototype 2 multiplies both the real part and the imaginary part of a `complex<float>` by a `float` scalar; Prototype 3 is a `float` scalar multiplied by a `complex<float>`, with the same result as the scalar multiplication of Prototype 2.

Standard semantics reference: [cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex).

## Function Prototype

The following function templates can be used in Host, AI Core SIMD programming, and AI Core SIMT programming; T can currently only be float.

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const complex<T>& left, const complex<T>& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const complex<T>& left, const T& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const T& left, const complex<T>& right) noexcept;
}
```

Host additionally provides two non-template overloads taking float by value:

```cpp
namespace asc::std {
constexpr complex<float> operator*(const complex<float>& left, float right) noexcept;
}
```

```cpp
namespace asc::std {
constexpr complex<float> operator*(float left, const complex<float>& right) noexcept;
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Component type of the ASC complex number; currently float only. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the multiplication, a complex number or a scalar float. |
| `right` | Input | Right operand of the multiplication, a complex number or a scalar float. |

Two complex numbers are computed by complex multiplication; the scalar overloads multiply both the real part and the imaginary part by the scalar and do not modify the inputs.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `asc::std::complex<float>` | Returns the complex value computed according to the corresponding complex arithmetic rule. |
| Prototype 2 | `asc::std::complex<float>` | Returns the complex value computed according to the corresponding complex arithmetic rule. |
| Prototype 3 | `asc::std::complex<float>` | Returns the complex value computed according to the corresponding complex arithmetic rule. |

## Constraints

- Only the float or `complex<float>` operations declared on this page are provided.
- Interface availability depends on the corresponding float math capability.

## Example

### SIMT programming: Calibrate a frequency response

Each SIMT thread reads one two-float record and writes adjacent real and imaginary components. The reference value is 1+i.

```cpp
#include <asc/std/complex>

__global__ void operator_dereference_per_sample(const float* iq, float* output, unsigned count)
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
    const auto adjusted = x * reference;
    output[2 * i] = adjusted.real();
    output[2 * i + 1] = adjusted.imag();
}
```

### SIMD programming: Calibrate a frequency response and scale a channel

Each channel has an I/Q calibration descriptor. Compute a real in-phase gain using the reference 1+i, then scale eight contiguous real samples with one vector multiply.

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_operator_dereference_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void operator_dereference_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const auto adjusted = x * reference;
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_operator_dereference_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_complex.md)
