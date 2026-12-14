# INT_MIN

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

Include `<asc/std/climits>`.

`INT_MIN` is the inclusive lower bound of the integer type `int` on the target.

## Declaration

Use `INT_MIN` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `INT_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Max-pool pairs

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Max-pool consecutive integer pairs at stride two. Each thread initializes its local maximum to `INT_MIN` and visits the two samples assigned to it. The input holds `2 × count` entries, the output holds `count`. `[-8,-4,INT_MIN,INT_MIN,-3,1]` produces `[-4,INT_MIN,1]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void max_pool_pairs(const int* samples, int* pooled, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    int best = INT_MIN;
    for (unsigned j = 0; j < 2; ++j) {
        best = asc::std::max(best, samples[2 * i + j]);
    }
    pooled[i] = best;
}
```

### SIMD programming: fill a masked score tile with the lower bound

Each vector core handles eight consecutive `int` scores. For the selected tile, fill the vector with `INT_MIN` to give that tile the lowest possible score in a subsequent maximum. Copy the other tiles through UB. Use separate, 32-byte-aligned input and output buffers, each holding `8 × number of cores` entries. With two cores and tile 1 selected, the first eight scores are copied and the next eight become `INT_MIN`.

```cpp
#include <asc/std/climits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void mask_scores(__ubuf__ int* tile)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_int32_t scores;
    asc_duplicate_scalar(scores, INT_MIN, active);
    asc_storealign(tile, scores, active);
}

__global__ __vector__ void mask_score_tile(__gm__ int* input, __gm__ int* output, unsigned selected)
{
    asc_init();
    const unsigned tile_id = block_idx;
    __ubuf__ int tile[8];
    if (tile_id == selected) {
        mask_scores(tile);
        asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    } else {
        asc_copy_gm2ub(tile, input + tile_id * 8, sizeof(tile));
        asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    }
    asc_copy_ub2gm(output + tile_id * 8, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
