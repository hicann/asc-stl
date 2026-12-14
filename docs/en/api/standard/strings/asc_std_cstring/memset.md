# asc::std::memset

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

`asc::std::memset` writes the specified number of bytes with the same byte value.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
void* memset(void* destination, int value, size_t count) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable void* destination with room for at least count bytes. |
| `value` | Input | Byte value written to each byte; converted to unsigned char before being written. |
| `count` | Input | Number of bytes to operate on; not automatically converted according to the type size of the source or destination object. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The destination range must be writable and accommodate count bytes; value is first converted to unsigned char and then written byte by byte.

## Example

### SIMT programming: Expand valid lengths to byte masks

Launch a one-dimensional grid covering `count` records, one record per active thread. Each input length produces one eight-byte attention mask. Fill the valid prefix with `0xFF` and all remaining bytes with zero. Cap the length at eight to stay in the current row. Lengths `[0,3,8]` produce an all-zero row, a row with three initial 255 bytes, and an all-255 row. Both counts are in bytes.

```cpp
#include <asc/std/cstring>

__global__ void make_attention_prefix(const unsigned char* valid_lengths, unsigned char* masks, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    auto row = masks + 8 * i;
    const unsigned length = valid_lengths[i] < 8 ? valid_lengths[i] : 8;
    asc::std::memset(row, 0xff, length);
    asc::std::memset(row + length, 0, 8 - length);
}
```

### SIMD programming: expand a per-tile fill byte

The compressed mask supplies one fill byte per tile. In control code, fill all four bytes of a local 32-bit word with `memset`. The vector function broadcasts that word into eight lanes to produce 32 output bytes. Each core writes eight words in a separate 32-byte-aligned `unsigned` buffer. Fill bytes `0x25` and `0xFF` produce tiles of repeated `0x25252525` and `0xFFFFFFFF`.

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask_words(__ubuf__ unsigned* tile, unsigned pattern)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_uint32_t values;
    asc_duplicate_scalar(values, pattern, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void expand_fill_mask(__gm__ unsigned char* codes, __gm__ unsigned* output)
{
    asc_init();
    const unsigned tile = block_idx;
    unsigned pattern;
    asc::std::memset(&pattern, codes[tile], sizeof(pattern));
    __ubuf__ unsigned values[8];
    fill_mask_words(values, pattern);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
