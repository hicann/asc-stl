# asc::std::int8_t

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

`asc::std::int8_t` is an exactly 8-bit signed integer ranging from `-128` to `127`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

Introduces the integer type of the same name provided by the system `<stdint.h>`; the bit width is guaranteed by the definition of that type.

```cpp
namespace asc::std {
using ::int8_t;
}
```

## Constraints

The platform must provide an integer type exactly 8 bits wide. The minimum-width alternative, `int_least8_t`, may be wider.

## Example

### SIMT programming: Center grayscale samples

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Center eight-bit grayscale samples at zero for a quantized network. Subtraction in `int` produces values from −128 through 127, all representable in `int8_t`. `[0,127,128,255]` produces `[-128,-1,0,127]`.

```cpp
#include <asc/std/cstdint>

__global__ void center_pixels(const asc::std::uint8_t* pixels, asc::std::int8_t* centered, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int value = int(pixels[i]) - 128;
    centered[i] = static_cast<asc::std::int8_t>(value);
}
```

### SIMD programming: clip the negative tail of quantized activations

Take the lane-wise maximum of quantized int8 activations and −5. An input tile starting with `[-128,-5,0,127]` produces `[-5,-5,0,127]`. Launch one core per complete tile of 32 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void clip_floor_vf(__ubuf__ asc::std::int8_t* tile)
{
    unsigned lanes = 32;
    const auto active = asc_update_mask_b8(lanes);
    vector_int8_t values, result;
    asc_loadalign(values, tile);
    vector_int8_t constant;
    asc_duplicate_scalar(constant, asc::std::int8_t{-5}, active);
    asc_max(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void clip_floor(__gm__ asc::std::int8_t* input, __gm__ asc::std::int8_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 32;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int8_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    clip_floor_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
