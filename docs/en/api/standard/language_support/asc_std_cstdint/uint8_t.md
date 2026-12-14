# asc::std::uint8_t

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

`asc::std::uint8_t` is an exactly 8-bit unsigned integer ranging from `0` to `255`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::uint8_t;
}
```

## Constraints

The platform must provide an integer type exactly 8 bits wide. The minimum-width alternative, `uint_least8_t`, may be wider.

## Example

### SIMT programming: Extract pixel flags

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Each descriptor stores pixel flags in its low four bits and a version in the high four. Load it as an unsigned octet and mask off the version. `[0x00,0xAB,0xF0,0xFF]` produces `[0,11,0,15]`.

```cpp
#include <asc/std/cstdint>

__global__ void extract_low_flags(const asc::std::uint8_t* descriptors, asc::std::uint8_t* flags, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    flags[i] = static_cast<asc::std::uint8_t>(descriptors[i] & 0x0fu);
}
```

### SIMD programming: invert a packed binary mask

Each byte represents eight valid positions. Invert all bits to swap foreground and background across the tile. Input bytes `[0x00,0xAA,0x81,0xFF]` produce `[0xFF,0x55,0x7E,0x00]`. Launch one core per complete tile of 32 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void invert_bitmap_vf(__ubuf__ asc::std::uint8_t* tile)
{
    unsigned lanes = 32;
    const auto active = asc_update_mask_b8(lanes);
    vector_uint8_t values, result;
    asc_loadalign(values, tile);
    vector_uint8_t constant;
    asc_duplicate_scalar(constant, asc::std::uint8_t{0xff}, active);
    asc_xor(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void invert_bitmap(__gm__ asc::std::uint8_t* input, __gm__ asc::std::uint8_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 32;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::uint8_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    invert_bitmap_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
