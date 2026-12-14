# Header asc/std/ccomplex

## Product Support

The kernel example on this page targets Ascend 950PR.

## Description

In C++17 and C++20, this header includes `<asc/std/complex>`. The complex type, its members and its operators come from that header.

## Usage

```cpp
#include <asc/std/ccomplex>
```

## Constraints

The implementation supports `asc::std::complex<float>`. Each component is a `float`, and an omitted component is initialized to zero. See the individual operations for their supported device modes.

## Example

### SIMD programming: Calibrate spectral power using a channel response

Each vector core handles eight float power values from one channel. Control code computes the squared magnitude of the complex channel response, then scales the contiguous tile by that power gain. A response of 1+2i scales each power value by 5. Each channel occupies 32 bytes in both buffers.

```cpp
#include <asc/std/ccomplex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_channel_power_gain(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float real = iq[2 * tile];
    const float imag = iq[2 * tile + 1];
    const asc::std::complex<float> response(real, imag);
    const float gain = asc::std::norm(response);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

### SIMT programming: Multiply frequency bins for cross-correlation

Launch a one-dimensional grid covering all bins. The signal and reference spectra each store alternating real and imaginary components. One thread multiplies a bin by the conjugate of its reference bin and writes both components. A signal of 3+4i and a reference of 1+2i produce 11−2i.

```cpp
#include <asc/std/ccomplex>

__global__ void correlate_iq(const float* samples, const float* reference,
                             float* correlation, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> x(samples[2 * i], samples[2 * i + 1]);
    const asc::std::complex<float> h(reference[2 * i], reference[2 * i + 1]);
    const auto product = x * asc::std::conj(h);
    correlation[2 * i] = product.real();
    correlation[2 * i + 1] = product.imag();
}
```

## Related APIs

[Construction](../asc_std_complex/complex_complex.md), [conjugation](../asc_std_complex/conj.md), [multiplication overloads](../asc_std_complex/operator_dereference.md), [complete interface list](../asc_std_complex/asc_std_complex.md)
