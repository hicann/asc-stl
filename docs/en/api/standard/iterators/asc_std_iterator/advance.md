# asc::std::advance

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

Header: `<asc/std/iterator>`.

`asc::std::advance` advances the iterator by the given distance.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

```cpp
namespace asc::std {
template<class InputIter, class Distance>
constexpr void advance(InputIter& __i, Distance __orig_n);
} // namespace asc::std
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `__i` | Input/Output | The iterator to be advanced, of type `InputIter`. |
| `__orig_n` | Input | The number of element steps, of type `Distance`, used after conversion to the iterator's `difference_type`; a negative value requires support for bidirectional movement. |

## Return Value

No return value.

## Constraints

- The advance path must stay within the valid range allowed for the iterator; iterators that support only forward movement must not use a negative distance.
- Random-access iterators advance by addition; bidirectional iterators increment or decrement according to the sign of the distance; other input iterators increment step by step.

## Example

### SIMD programming: Move a cursor within its tile

Advance three positions, then retreat one and read index 2. The caller provides four elements, making both moves valid. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [9].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace advance_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    auto* cursor = row;
    asc::std::advance(cursor, 3);
    asc::std::advance(cursor, -1);
    return *cursor;
}
}

__global__ __vector__ void advance_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += advance_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += advance_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Move a cursor within its tile

Advance three positions, then retreat one and read index 2. The caller provides four elements, making both moves valid. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [5,4].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace advance_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    auto* cursor = row;
    asc::std::advance(cursor, 3);
    asc::std::advance(cursor, -1);
    return *cursor;
}
}

__global__ void advance_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = advance_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
