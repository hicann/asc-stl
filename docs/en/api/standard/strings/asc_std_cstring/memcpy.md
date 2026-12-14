# asc::std::memcpy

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

Header: `<asc/std/cstring>`.

`asc::std::memcpy` copies the specified number of bytes between non-overlapping memory regions.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
template<int = 0> void* memcpy(void* destination, const void* source, size_t count) noexcept;
} // namespace asc::std
```

Device code uses the function template shown above and can call `asc::std::memcpy(dst, src, count)` directly. Hosted builds using GCC 9 or earlier import the system `::memcpy` and use the ordinary function call syntax.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| Unnamed int parameter | Defaults to 0, participates only in template overload ranking, and does not represent the type of the object to copy; the caller usually does not need to provide it. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable void* destination with room for at least count bytes. |
| `source` | Input | Readable const void* source with at least count bytes available. |
| `count` | Input | Number of bytes to operate on; not automatically converted according to the type size of the source or destination object. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Both ranges must be valid and disjoint. Copying continues past zero bytes until `count` bytes have been copied. Use `memmove` when the ranges may overlap.

## Example

### SIMT programming: Read an unaligned feature ID

Launch a one-dimensional grid covering `count` records, one record per active thread. A record contains one flag byte followed by a 32-bit unsigned feature ID in device byte order. Copy the potentially unaligned field into a distinct local `unsigned` object before reading its value. On little-endian 950PR, `[1,0x34,0x12,0,0]` yields ID 4660. Input and output buffers are separate.

```cpp
#include <asc/std/cstring>

__global__ void extract_feature_id(const unsigned char* packets, unsigned* feature_ids, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto field = packets + 5 * i + 1;
    unsigned feature_id = 0;
    asc::std::memcpy(&feature_id, field, sizeof(feature_id));
    feature_ids[i] = feature_id;
}
```

### SIMD programming: decode a tile gain

Tile metadata stores each gain as a 32-bit IEEE 754 bit pattern. In control code, copy its four bytes from a local integer into a distinct local float before multiplying eight samples with vector instructions. Use separate, 32-byte-aligned input and output buffers, eight floats per core. If the inputs are all 3 and two tiles have gain bits `0x3F800000` and `0x40000000`, their output tiles contain 3 and 6, respectively.

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void decode_tile_gain(__gm__ float* input, __gm__ unsigned* gain_bits,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned bits = gain_bits[tile];
    float gain;
    asc::std::memcpy(&gain, &bits, sizeof(gain));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
