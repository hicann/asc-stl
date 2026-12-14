# asc::std::linalg::conjugated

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

`asc::std::linalg::conjugated` creates a non-owning multidimensional view that observes elements as their complex conjugates.

Standard semantics reference: [cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std::linalg {
template<class ElementType, class Extents, class Layout, class Accessor> constexpr auto conjugated(mdspan<ElementType, Extents, Layout, Accessor> input);
} // namespace asc::std::linalg
```

### Prototype 2

```cpp
namespace asc::std::linalg {
template<class ElementType, class Extents, class Layout, class NestedAccessor> constexpr auto conjugated(mdspan<ElementType, Extents, Layout, conjugated_accessor<NestedAccessor>> input);
} // namespace asc::std::linalg
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ElementType` | Element type accessed by the view; determines the types of reads, transformations, and return values. |
| `Extents` | Dimension, index mapping, layout, or access policy type used by the multidimensional view. |
| `Layout` | Dimension, index mapping, layout, or access policy type used by the multidimensional view. |
| `Accessor` | Dimension, index mapping, layout, or access policy type used by the multidimensional view. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | Provides a non-owning multidimensional data view; the underlying storage must remain valid while the view is in use. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ElementType` | Element type accessed by the view; determines the types of reads, transformations, and return values. |
| `Extents` | Dimension, index mapping, layout, or access policy type used by the multidimensional view. |
| `Layout` | Dimension, index mapping, layout, or access policy type used by the multidimensional view. |
| `NestedAccessor` | Underlying accessor type; provides the data handle, element access, and offset operations. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | Provides a non-owning multidimensional data view; the underlying storage must remain valid while the view is in use. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `auto` | Returns a non-owning multidimensional view that observes elements as their complex conjugates. |
| Prototype 2 | `auto` | Returns a non-owning multidimensional view that observes elements as their complex conjugates. |

## Constraints

- For the delivered valid instances of the mdspan, accessor, scaling, and conjugation operations it depends on, the availability is Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Read quadrature filter coefficients per record

Each descriptor holds two complex taps. Read the imaginary part of the second conjugated tap to obtain a quadrature weight for matched filtering. Each thread scales one record using its descriptor.

```cpp
#include <asc/std/linalg>

__global__ void mix_conjugated(const float* tables, const float* samples,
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
    using Shape = asc::std::extents<unsigned, 2>;
    asc::std::mdspan<Complex, Shape> response(taps);
    const auto matched = asc::std::linalg::conjugated(response);
    const float coefficient = matched(1).imag();
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD programming: Reuse quadrature filter coefficients across a tile

Each descriptor holds two complex taps. Read the imaginary part of the second conjugated tap to obtain a quadrature weight for matched filtering. Each core reads one channel descriptor and scales eight contiguous samples by that coefficient in vector registers.

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_conjugated_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_conjugated_tile(__gm__ float* input, __gm__ float* tables,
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
    using Shape = asc::std::extents<unsigned, 2>;
    asc::std::mdspan<Complex, Shape> response(taps);
    const auto matched = asc::std::linalg::conjugated(response);
    const float coefficient = matched(1).imag();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_conjugated_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_linalg.md)
