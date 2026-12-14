# FLT_MIN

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

Include `<asc/std/cfloat>`.

`FLT_MIN` describes `float` and gives its smallest positive normal value. See `FLT_TRUE_MIN` for the smallest representable positive value, including subnormals.

## Declaration

Use `FLT_MIN` without parentheses. On 950PR the expression has type `float`.

## Constraints

The comparison threshold comes from the target floating-point format. The example specifies the layout of the encoded input.

## Example

### SIMT programming: Select normal denominators

Inputs are finite IEEE 754 magnitude encodings with the sign bit cleared. Flag denominators whose values are normal. Zero and subnormal magnitudes go to a separate normalization path. On the tested 950PR configuration, input `[0x0, 0x1, 0x7fffff, 0x800000, 0x800001]` produces `[0, 0, 0, 1, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_flt_min(const unsigned* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float boundary = static_cast<float>(FLT_MIN);
    constexpr auto encoding = asc::std::bit_cast<unsigned>(boundary);
    result[i] = magnitude_bits[i] >= encoding;
}
```

### SIMD programming: Floor positive normalization denominators

Each vector core handles eight contiguous nonnegative floats. Raise values below FLT_MIN to that floor before normalization.

```cpp
#include <asc/std/cfloat>
#include "c_api/asc_simd.h"

__simd_vf__ inline void tile_check_flt_min(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void apply_check_flt_min(__gm__ float* input, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const float floor = FLT_MIN;
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    tile_check_flt_min(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
