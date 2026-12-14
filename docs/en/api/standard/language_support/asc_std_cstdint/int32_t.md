# asc::std::int32_t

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

Header: `<asc/std/cstdint>`.

`asc::std::int32_t` is an exactly 32-bit signed integer ranging from `-2147483648` to `2147483647`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::int32_t;
}
```

## Constraints

The platform must provide an integer type exactly 32 bits wide. The minimum-width alternative, `int_least32_t`, may be wider.

## Example

### SIMT programming: Compute channel-pair dot products

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Each thread computes the dot product of two two-channel int8 vectors stored as `[a0,a1,b0,b1]`. The input has `4 × count` elements. Accumulate in `int32_t` to retain both products. Groups `[127,127,127,127]` and `[-128,127,127,-128]` produce `32258` and `-32512`.

```cpp
#include <asc/std/cstdint>

__global__ void dot_channel_pairs(const asc::std::int8_t* channels, asc::std::int32_t* dots, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto group = channels + 4 * i;
    dots[i] = static_cast<asc::std::int32_t>(group[0]) * group[2]
            + static_cast<asc::std::int32_t>(group[1]) * group[3];
}
```

### SIMD programming: correct the zero point of a score tile

Apply a zero-point correction of +3 to a contiguous tile of 32-bit accumulators. Inputs must be at most `INT32_MAX - 3` so every result fits. `[-10,0,12,40]` at the start of a tile produces `[-7,3,15,43]`. Launch one core per complete tile of 8 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void shift_score_zero_vf(__ubuf__ asc::std::int32_t* tile)
{
    unsigned lanes = 8;
    const auto active = asc_update_mask_b32(lanes);
    vector_int32_t values, result;
    asc_loadalign(values, tile);
    asc_add_scalar(result, values, 3, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void shift_score_zero(__gm__ asc::std::int32_t* input, __gm__ asc::std::int32_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int32_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    shift_score_zero_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
