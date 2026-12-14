# asc::std::size_t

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

Include `<asc/std/cstring>`.

`asc::std::size_t` is the unsigned result type of sizeof. The count passed to memcpy, memmove and memset is in bytes. The count returned by strlen excludes the terminating null.

## Declaration

```cpp
namespace asc::std {
using size_t = decltype(sizeof(0));
}
```

## Constraints

Check representability before converting wider or signed values. The underlying integer type depends on the target.

## Example

### SIMT programming: Build byte counts for fixed slots

Launch a one-dimensional grid covering `count` records, one record per active thread. The first byte of a four-byte record declares its payload length, but only three bytes remain in the slot. Store the bounded count as `asc::std::size_t` so a later copy can use it directly. Declared lengths `[0,3,8]` yield safe byte counts `[0,3,3]`.

```cpp
#include <asc/std/cstring>

__global__ void slot_payload_sizes(const unsigned char* records, asc::std::size_t* bytes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto row = records + 4 * i;
    const asc::std::size_t declared = row[0];
    constexpr asc::std::size_t capacity = 3;
    bytes[i] = declared < capacity ? declared : capacity;
}
```

### SIMD programming: select complete rows for DMA

A row selection operator processes eight floats (32 bytes) per row. Each core reads a valid input row number from `indices`, uses `size_t` to compute its element offset, then copies the row through UB to the core’s output row. The input and output buffers are separate and 32-byte aligned. With input rows filled with 1, 2 and 3, a two-core launch with indices `[2,0]` produces rows filled with 3 and 1.

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_rows(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    const asc::std::size_t first = static_cast<asc::std::size_t>(indices[row]) * width;
    __ubuf__ float values[width];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * width, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
