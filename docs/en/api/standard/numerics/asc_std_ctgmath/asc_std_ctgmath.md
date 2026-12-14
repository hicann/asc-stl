# Header asc/std/ctgmath

## Product Support

The kernel example on this page targets Ascend 950PR.

## Description

`<asc/std/ctgmath>` includes both `<asc/std/cmath>` and `<asc/std/complex>`. The real and complex operations are declared in those two headers. This include path is available in C++17 and C++20.

## Usage

```cpp
#include <asc/std/ctgmath>
```

## Constraints

Both `abs(float)` and `abs(const complex<float>&)` return `float`. The complex overload requires SIMT mode on the device. `norm` returns the squared magnitude and `conj` returns a conjugate of type `complex<float>`.

## Example

### SIMT programming: Measure per-sample amplitude error

One thread reads an interleaved I/Q sample and its real target amplitude. The inner complex overload takes the magnitude. The outer real overload takes the absolute difference from the target. For a sample of 3+4i and a target of 7, the error is 2.

```cpp
#include <asc/std/ctgmath>

__global__ void measure_iq_error(const float* iq, const float* amplitude,
                                 float* error, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> x(iq[2 * i], iq[2 * i + 1]);
    error[i] = asc::std::abs(asc::std::abs(x) - amplitude[i]);
}
```

### SIMD programming: Apply a channel-specific noise floor

Each vector core reads the real and imaginary parts of the channel noise reference. Its squared magnitude is the power floor. The core loads eight contiguous float power values, takes the elementwise maximum in vector registers and writes the result back. A reference of 1+2i raises values below 5 to 5.

```cpp
#include <asc/std/ctgmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void floor_tile(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void floor_spectrum_power(__gm__ float* input, __gm__ float* iq, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const float real = iq[2 * id];
    const float imag = iq[2 * id + 1];
    const asc::std::complex<float> noise(real, imag);
    const float floor = asc::std::norm(noise);
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    floor_tile(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

[Real math interfaces](../asc_std_cmath/asc_std_cmath.md), [norm overloads](../asc_std_complex/norm.md), [conj overloads](../asc_std_complex/conj.md), [complex interface list](../asc_std_complex/asc_std_complex.md)
