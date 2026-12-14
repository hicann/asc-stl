# asc::std::uint16_t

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

`asc::std::uint16_t` is an exactly 16-bit unsigned integer ranging from `0` to `65535`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::uint16_t;
}
```

## Constraints

The platform must provide an integer type exactly 16 bits wide. The minimum-width alternative, `uint_least16_t`, may be wider.

## Example

### SIMT programming: Pack RGB565 pixels

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Pack interleaved RGB888 into one RGB565 value per pixel. The input has `3 × count` bytes. The high five bits hold red, the middle six green and the low five blue. Pure red, green, blue and white produce `0xF800`, `0x07E0`, `0x001F` and `0xFFFF`.

```cpp
#include <asc/std/cstdint>

__global__ void pack_rgb565(const asc::std::uint8_t* rgb, asc::std::uint16_t* packed, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pixel = rgb + 3 * i;
    const unsigned r = pixel[0] >> 3;
    const unsigned g = pixel[1] >> 2;
    const unsigned b = pixel[2] >> 3;
    packed[i] = static_cast<asc::std::uint16_t>((r << 11) | (g << 5) | b);
}
```

### SIMD programming: extract 12-bit sensor readings

The low 12 bits of each 16-bit sample contain the raw intensity, and the high four bits contain status. Mask a whole tile with `0x0FFF`. `[0xF012,0x0FFF,0x3000,0x1234]` at the start of a tile produces `[18,4095,0,564]`. Launch one core per complete tile of 16 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void unpack_sensor12_vf(__ubuf__ asc::std::uint16_t* tile)
{
    unsigned lanes = 16;
    const auto active = asc_update_mask_b16(lanes);
    vector_uint16_t values, result;
    asc_loadalign(values, tile);
    vector_uint16_t constant;
    asc_duplicate_scalar(constant, asc::std::uint16_t{0x0fff}, active);
    asc_and(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void unpack_sensor12(__gm__ asc::std::uint16_t* input, __gm__ asc::std::uint16_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 16;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::uint16_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    unpack_sensor12_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
