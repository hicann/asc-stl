# asc::std::int16_t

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

`asc::std::int16_t` is an exactly 16-bit signed integer ranging from `-32768` to `32767`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::int16_t;
}
```

## Constraints

The platform must provide an integer type exactly 16 bits wide. The minimum-width alternative, `int_least16_t`, may be wider.

## Example

### SIMT programming: Decode little-endian PCM

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Decode little-endian PCM16 samples from `2 × count` bytes. Combine each pair as a nonnegative `int`, then interpret its sign bit before storing an `int16_t`. Hexadecimal pairs `[00,80]`, `[34,12]`, `[FF,FF]` produce `[-32768,4660,-1]`.

```cpp
#include <asc/std/cstdint>

__global__ void decode_audio_samples(const asc::std::uint8_t* little_endian, asc::std::int16_t* samples, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int word = int(little_endian[2 * i]) | (int(little_endian[2 * i + 1]) << 8);
    const int signed_value = word < 32768 ? word : word - 65536;
    samples[i] = static_cast<asc::std::int16_t>(signed_value);
}
```

### SIMD programming: compute saturating PCM16 magnitudes

Clamp decoded samples to at least −32767, then take absolute values so the magnitude of −32768 saturates to a representable `int16_t`. `[-32768,-7,0,9]` at the start of a tile produces `[32767,7,0,9]`. Launch one core per complete tile of 16 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void audio_magnitudes_vf(__ubuf__ asc::std::int16_t* tile)
{
    unsigned lanes = 16;
    const auto active = asc_update_mask_b16(lanes);
    vector_int16_t values, result;
    asc_loadalign(values, tile);
    vector_int16_t constant;
    asc_duplicate_scalar(constant, asc::std::int16_t{-32767}, active);
    asc_max(values, values, constant, active);
    asc_abs(result, values, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void audio_magnitudes(__gm__ asc::std::int16_t* input, __gm__ asc::std::int16_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 16;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int16_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    audio_magnitudes_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
