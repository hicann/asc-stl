# UCHAR_MAX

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

Header: `<asc/std/climits>`.

`UCHAR_MAX` is the inclusive upper bound of the integer type `unsigned char` on this target.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `UCHAR_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

Converting an integer to an unsigned type reduces it modulo the number of values that type can represent. Converting one past its maximum back to that type gives zero.

## Example

### SIMD programming: Invert alpha values

Invert an eight-bit alpha channel. Each vector core processes 32 consecutive unsigned bytes. Broadcast `UCHAR_MAX` to the vector register and subtract the input lane by lane. The two separate, 32-byte-aligned GM buffers each contain `32 × number of cores` entries. If a tile starts with `[0,127,128,255]`, its output starts with `[255,128,127,0]`.

```cpp
#include <asc/std/climits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void invert_alpha(__ubuf__ unsigned char* tile)
{
    unsigned count = 32;
    vector_bool active = asc_update_mask_b8(count);
    vector_uint8_t pixels, white, result;
    asc_loadalign(pixels, tile);
    asc_duplicate_scalar(white, static_cast<unsigned char>(UCHAR_MAX), active);
    asc_sub(result, white, pixels, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void invert_alpha_tiles(__gm__ unsigned char* input, __gm__ unsigned char* output)
{
    asc_init();
    __ubuf__ unsigned char tile[32];
    const auto offset = block_idx * sizeof(tile);
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    invert_alpha(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

### SIMT programming: apply per-pixel exposure corrections

The input pixels are unsigned eight-bit values. Each pixel has its own signed 16-bit exposure correction. A thread adds in `int` and clamps its result to `[0,UCHAR_MAX]`. Use a one-dimensional grid covering the `count` input and output entries. Pixels `[10,250,40]` with corrections `[-15,12,2]` produce `[0,255,42]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void adjust_exposure(const unsigned char* pixels, const short* correction,
                                unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const int corrected = int(pixels[i]) + correction[i];
        output[i] = static_cast<unsigned char>(asc::std::clamp(corrected, 0, int(UCHAR_MAX)));
    }
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
