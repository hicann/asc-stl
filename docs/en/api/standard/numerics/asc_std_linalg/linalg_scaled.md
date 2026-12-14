# asc::std::linalg::scaled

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

`asc::std::linalg::scaled` creates a non-owning multidimensional view that scales elements by a scalar.

Standard semantics reference: [cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg).

## Function Prototype

The following return type is expressed through the accessor's public member type; `add_const_t` is equivalent to the return type in the header.

```cpp
namespace asc::std::linalg {
template<class ScalingFactor, class Element, class Extents, class Layout, class Accessor>
constexpr mdspan<add_const_t<typename scaled_accessor<ScalingFactor, Accessor>::element_type>,
    Extents, Layout, scaled_accessor<ScalingFactor, Accessor>>
scaled(ScalingFactor scaling_factor, mdspan<Element, Extents, Layout, Accessor> input);
} // namespace asc::std::linalg
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ScalingFactor` | Type of the scaling factor; must be multipliable with element values. |
| `Element` | Element type of the underlying multidimensional view. |
| `Extents` | Extents type of the underlying multidimensional view. |
| `Layout` | Layout type of the underlying multidimensional view. |
| `Accessor` | Accessor type of the underlying multidimensional view. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `scaling_factor` | Input | Scalar scaling factor; every element in the view is read after being scaled by this factor. |
| `input` | Input | Provides a non-owning multidimensional data view; the underlying storage must remain valid while the view is in use. |

## Return Value

| Return type | Description |
| --- | --- |
| `mdspan<add_const_t<typename scaled_accessor<ScalingFactor, Accessor>::element_type>, Extents, Layout, scaled_accessor<ScalingFactor, Accessor>>` | Returns a non-owning multidimensional view that scales elements by a scalar. |

## Constraints

- The scaling factor must be multipliable with the underlying element type; the result type is determined by the multiplication expression.
- The returned view borrows the storage of `input` and copies the mapping and the scaling accessor; the underlying storage must remain valid while the returned view is in use.
- Reads compute the result through the scaling accessor and do not modify the underlying elements; device use additionally requires the underlying accessor, the storage address space, and the multiplication operation to support the corresponding programming mode.

## Example

### SIMT programming: Read calibrated channel gains per record

Read (1,0) through a scaled view of a 2×2 weight matrix. The coefficient is twice the stored weight, leaving the original matrix available to other channels. Each thread scales one record using its descriptor.

```cpp
#include <asc/std/linalg>

__global__ void mix_scaled(const float* tables, const float* samples,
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
    float matrix[] = {a, b, c, d};
    using Shape = asc::std::extents<unsigned, 2, 2>;
    asc::std::mdspan<float, Shape> weights(matrix);
    const auto calibrated = asc::std::linalg::scaled(2.0f, weights);
    const float coefficient = calibrated(1, 0);
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD programming: Reuse calibrated channel gains across a tile

Read (1,0) through a scaled view of a 2×2 weight matrix. The coefficient is twice the stored weight, leaving the original matrix available to other channels. Each core reads one channel descriptor and scales eight contiguous samples by that coefficient in vector registers.

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_scaled_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_scaled_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    float matrix[] = {a, b, c, d};
    using Shape = asc::std::extents<unsigned, 2, 2>;
    asc::std::mdspan<float, Shape> weights(matrix);
    const auto calibrated = asc::std::linalg::scaled(2.0f, weights);
    const float coefficient = calibrated(1, 0);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_scaled_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_linalg.md)
