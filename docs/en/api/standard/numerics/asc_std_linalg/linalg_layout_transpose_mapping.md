# asc::std::linalg::layout_transpose::mapping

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

`asc::std::linalg::layout_transpose::mapping` maps multidimensional indices to underlying storage offsets according to the specified layout.

Standard semantics reference: [cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg).

## Declaration

Member of: [`asc::std::linalg::layout_transpose`](linalg_layout_transpose.md).

```cpp
// Excerpt of the declaration inside the asc::std::linalg::layout_transpose class; template parameters and other members are provided by the enclosing class.
template<class Extents> struct mapping;
```

## Constraints

- Transposition applies only to rank-2 matrix views or mappings; the two dimensions and the corresponding strides are swapped, and no arbitrary-rank axis permutation is provided.

- For the delivered valid instances of the mdspan, accessor, scaling, and conjugation operations it depends on, the availability is Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Read channel mixing matrices per record

Each descriptor stores a row-major 2×2 mixing matrix. Read (0,1) of its transpose, corresponding to (1,0) in the original, for the inter-channel coupling coefficient. Each thread scales one record using its descriptor.

```cpp
#include <asc/std/linalg>

__global__ void mix_layout_transpose_mapping(const float* tables, const float* samples,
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
    using Layout = asc::std::linalg::layout_transpose<asc::std::layout_right>;
    asc::std::layout_right::mapping<Shape> original;
    Layout::mapping<Shape> transposed(original);
    const float coefficient = matrix[transposed(0, 1)];
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD programming: Reuse channel mixing matrices across a tile

Each descriptor stores a row-major 2×2 mixing matrix. Read (0,1) of its transpose, corresponding to (1,0) in the original, for the inter-channel coupling coefficient. Each core reads one channel descriptor and scales eight contiguous samples by that coefficient in vector registers.

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_layout_transpose_mapping_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_layout_transpose_mapping_tile(__gm__ float* input, __gm__ float* tables,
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
    using Layout = asc::std::linalg::layout_transpose<asc::std::layout_right>;
    asc::std::layout_right::mapping<Shape> original;
    Layout::mapping<Shape> transposed(original);
    const float coefficient = matrix[transposed(0, 1)];
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_layout_transpose_mapping_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [`asc::std::linalg::layout_transpose`](linalg_layout_transpose.md)
- [API list for this header](asc_std_linalg.md)
