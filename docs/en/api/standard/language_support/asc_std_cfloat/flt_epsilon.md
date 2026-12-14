# FLT_EPSILON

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

`FLT_EPSILON` describes `float` and gives the gap between one and the next representable value above one. Adjacent values at other magnitudes may have different spacing.

## Declaration

Use `FLT_EPSILON` without parentheses. On 950PR the expression has type `float`.

## Constraints

The comparison threshold comes from the target floating-point format. The example specifies the layout of the encoded input.

## Example

### SIMT programming: Test calibration residuals at unit scale

The input contains finite nonnegative, normalized residuals encoded as IEEE 754 words. Compare them with the gap from one to the next representable value and emit a convergence mask. The comparison is specific to unit scale. On the tested 950PR configuration, input `[0x0, 0x33ffffff, 0x34000000, 0x34000001, 0x800000]` produces `[1, 1, 1, 0, 1]`.

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_flt_epsilon(const unsigned* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float boundary = static_cast<float>(FLT_EPSILON);
    constexpr auto encoding = asc::std::bit_cast<unsigned>(boundary);
    result[i] = magnitude_bits[i] <= encoding;
}
```

### SIMD programming: Floor a variance at unit scale

Each vector core handles eight contiguous nonnegative floats. Raise values below FLT_EPSILON to that floor before taking the standard deviation.

```cpp
#include <asc/std/cfloat>
#include "c_api/asc_simd.h"

__simd_vf__ inline void tile_check_flt_epsilon(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void apply_check_flt_epsilon(__gm__ float* input, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const float floor = FLT_EPSILON;
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    tile_check_flt_epsilon(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
