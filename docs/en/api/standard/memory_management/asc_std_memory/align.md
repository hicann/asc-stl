# asc::std::align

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

Header: `<asc/std/memory>`.

`asc::std::align` finds a position in caller-provided storage that satisfies the size and alignment requirements.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

```cpp
namespace asc::std {
void* align(size_t alignment, size_t size, void*& pointer, size_t& space) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `alignment` | Input | The byte alignment value; must be a non-negative integer power of two, for example 1, 2, 4, or 8. |
| `size` | Input | The number of contiguous bytes required at the aligned address. |
| `pointer` | Input/Output | On input, the start of the available buffer; on success it is advanced to the address satisfying alignment while space is correspondingly reduced, and on failure both are left unchanged. |
| `space` | Input/Output | On input, the number of contiguous bytes available starting at `pointer`; on success only the padding bytes consumed to align the start are deducted, not `size`. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the storage address satisfying the required alignment; returns a null pointer when the space is insufficient. |

## Constraints

- The caller must provide valid contiguous storage of at least `space` bytes starting at `pointer`; this interface allocates no memory and constructs no objects.
- Returns `nullptr` and leaves `pointer` and `space` unchanged when `alignment` is invalid, `pointer` is null, rounding the address overflows, or the remaining space is insufficient.
- On success, returns the aligned address and updates `pointer`; `space` is reduced only by the alignment padding bytes.

## Example

### SIMD programming: Align a tile descriptor inside scratch

Reserve 16-byte-aligned storage from an unaligned offset. On an undersized request the pointer and capacity stay unchanged. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace align_record_simd_detail {
__aicore__ int valid_length(int a, int b)
{
    alignas(16) unsigned char bytes[32]{};
    void* cursor = bytes + 1;
    asc::std::size_t remaining = 31;
    if (asc::std::align(16, sizeof(int), cursor, remaining) == nullptr) { return -1; }
    int* tile = asc::std::construct_at(static_cast<int*>(cursor), a + b);
    void* short_cursor = bytes + 1;
    asc::std::size_t short_space = 1;
    const bool refused = !asc::std::align(16, sizeof(int), short_cursor, short_space);
    const int result = refused && short_cursor == bytes + 1 && short_space == 1 ? *tile : -1;
    asc::std::destroy_at(tile);
    return result;
}
}

__global__ __vector__ void align_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = align_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT programming: Align a tile descriptor inside scratch

Reserve 16-byte-aligned storage from an unaligned offset. On an undersized request the pointer and capacity stay unchanged. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace align_record_simt_detail {
CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(16) unsigned char bytes[32]{};
    void* cursor = bytes + 1;
    asc::std::size_t remaining = 31;
    if (asc::std::align(16, sizeof(int), cursor, remaining) == nullptr) { return -1; }
    int* tile = asc::std::construct_at(static_cast<int*>(cursor), a + b);
    void* short_cursor = bytes + 1;
    asc::std::size_t short_space = 1;
    const bool refused = !asc::std::align(16, sizeof(int), short_cursor, short_space);
    const int result = refused && short_cursor == bytes + 1 && short_space == 1 ? *tile : -1;
    asc::std::destroy_at(tile);
    return result;
}
}

__global__ void align_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = align_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
