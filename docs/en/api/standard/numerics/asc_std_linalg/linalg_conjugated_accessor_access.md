# asc::std::linalg::conjugated_accessor::access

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

Header: `<asc/std/linalg>`.

`asc::std::linalg::conjugated_accessor::access` reads the element at the given index and returns the conjugation result by value, without modifying the original element.

Standard semantics reference: [cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg).

## Function Prototype

Member of: [`asc::std::linalg::conjugated_accessor`](linalg_conjugated_accessor.md).

```cpp
// Excerpt of the declaration inside the asc::std::linalg::conjugated_accessor class; template parameters and other members are provided by the enclosing class.
constexpr reference access(data_handle_type pointer, size_t index) const noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Underlying data handle, pointing to the storage of the element to be accessed. |
| `index` | Input | Element index of the element to be accessed, relative to the handle's origin. |

## Return Value

In the example on this page, `reference` is actually `asc::std::complex<float>`; the conjugation result is returned by value and is not a reference to the original array element.

| Return type | Description |
| --- | --- |
| `reference` | Returns the result of the conjugation computation; the concrete return type is determined by `reference`, and whether it is a C++ reference cannot be judged from this alias alone. |

## Constraints

- The data handle must allow the nested accessor to access that index; the underlying storage must remain valid during the call.
- The element type and the conjugation operation must satisfy the requirements of the nested accessor and the conjugation function.

## Example

### SIMT programming: Read quadrature filter coefficients per record

Two complex taps are stored as interleaved real and imaginary components. Use the imaginary part of the second conjugated tap for quadrature mixing. Each thread scales one record using its descriptor.

```cpp
#include <asc/std/linalg>

__global__ void mix_conjugated_accessor_access(const float* tables, const float* samples,
                              float* output, unsigned count)
{
    const auto chan = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (chan >= count) {
        return;
    }
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Base = asc::std::default_accessor<Complex>;
    using Accessor = asc::std::linalg::conjugated_accessor<Base>;
    Accessor accessor(Base{});
    const float coefficient = accessor.access(taps, 1).imag();
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD programming: Reuse quadrature filter coefficients across a tile

Two complex taps are stored as interleaved real and imaginary components. Use the imaginary part of the second conjugated tap for quadrature mixing. Each core reads one channel descriptor and scales eight contiguous samples by that coefficient in vector registers.

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_conjugated_accessor_access_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_conjugated_accessor_access_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Base = asc::std::default_accessor<Complex>;
    using Accessor = asc::std::linalg::conjugated_accessor<Base>;
    Accessor accessor(Base{});
    const float coefficient = accessor.access(taps, 1).imag();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_conjugated_accessor_access_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [`asc::std::linalg::conjugated_accessor`](linalg_conjugated_accessor.md)
- [API list for this header](asc_std_linalg.md)
