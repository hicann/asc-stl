# asc::std::uint32_t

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

`asc::std::uint32_t` is an exactly 32-bit unsigned integer ranging from `0` to `4294967295`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::uint32_t;
}
```

## Constraints

The platform must provide an integer type exactly 32 bits wide. The minimum-width alternative, `uint_least32_t`, may be wider.

## Example

### SIMT programming: Split sparse coordinates

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Split a packed sparse-coordinate key into its 16-bit row and column. Each thread writes two output entries in `[row,column]` order, so the output has `2 × count` entries. Keys `[0,0x00010002,0xFFFF0003]` decode to `[(0,0),(1,2),(65535,3)]`.

```cpp
#include <asc/std/cstdint>

__global__ void decode_tensor_coords(const asc::std::uint32_t* keys, asc::std::uint16_t* coords, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::uint32_t key = keys[i];
    coords[2 * i] = static_cast<asc::std::uint16_t>(key >> 16);
    coords[2 * i + 1] = static_cast<asc::std::uint16_t>(key & 0xffffu);
}
```

### SIMD programming: generate unsigned radix-sort keys

The input holds 32-bit two’s-complement signed integer bit patterns as `uint32_t`. Flipping the sign bit makes unsigned radix order correspond to the original signed order. The bit patterns for −2, −1, 0 and 1 produce `0x7FFFFFFE`, `0x7FFFFFFF`, `0x80000000`, `0x80000001`. Launch one core per complete tile of 8 elements. Input and output each occupy 32 bytes per tile in separate 32-byte-aligned GM buffers.

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void encode_sort_keys_vf(__ubuf__ asc::std::uint32_t* tile)
{
    unsigned lanes = 8;
    const auto active = asc_update_mask_b32(lanes);
    vector_uint32_t values, result;
    asc_loadalign(values, tile);
    vector_uint32_t constant;
    asc_duplicate_scalar(constant, UINT32_C(0x80000000), active);
    asc_xor(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void encode_sort_keys(__gm__ asc::std::uint32_t* input, __gm__ asc::std::uint32_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::uint32_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    encode_sort_keys_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
