# asc::std::ranges::prev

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

`asc::std::ranges::prev` returns a copy of the iterator after the move; a positive step count moves a bidirectional iterator backward, and a negative step count moves it forward. constexpr capability is retained when the call can be used in a constant expression.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Declaration

`asc::std::ranges::prev` is a callable object. The object and its call operator are provided by the header; its type can be queried through the public name.

```cpp
namespace asc::std::ranges {
using prev_object_type = decltype(::asc::std::ranges::prev);
}
```

## Constraints

- The interface can be used in C++17 and C++20; calls on the device side must still satisfy the call position requirements of the iterators and element operations used.
- All forms require a bidirectional iterator; supports `prev(i)`, `prev(i, n)`, and `prev(i, n, bound)`, returning a copy after the move.
- A positive distance moves backward, and a negative distance moves forward; a negative distance also works for bidirectional iterators and does not require random access.
- In the bounded form, `bound` has the same type as `i`; the move direction must be consistent with the bound, and the positions passed over must be valid.

## Example

### SIMD programming: Move a cursor within its tile

Retreat one and then two steps from the end. A final request to retreat five steps stops at the row’s start. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [9].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace ranges_prev_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    int* last = row + 4;
    auto tail = asc::std::ranges::prev(last);
    auto one = asc::std::ranges::prev(tail, 2);
    auto bounded = asc::std::ranges::prev(one, 5, row);
    return bounded == row ? *one : -1;
}
}

__global__ __vector__ void ranges_prev_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += ranges_prev_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += ranges_prev_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Move a cursor within its tile

Retreat one and then two steps from the end. A final request to retreat five steps stops at the row’s start. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [2,7].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace ranges_prev_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    int* last = row + 4;
    auto tail = asc::std::ranges::prev(last);
    auto one = asc::std::ranges::prev(tail, 2);
    auto bounded = asc::std::ranges::prev(one, 5, row);
    return bounded == row ? *one : -1;
}
}

__global__ void ranges_prev_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = ranges_prev_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
