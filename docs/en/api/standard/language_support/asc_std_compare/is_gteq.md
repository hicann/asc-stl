# asc::std::is_gteq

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

Header: `<asc/std/compare>`.

`asc::std::is_gteq` evaluates `value >= 0` and returns bool. It tests whether the comparison result is greater than or equivalent to zero.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Function Prototype

```cpp
namespace asc::std {
constexpr bool is_gteq(partial_ordering value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The `partial_ordering` result to test, such as `partial_ordering::less`. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` for `greater`, `equivalent` and `false` for every other result. |

## Constraints

- `weak_ordering` and `strong_ordering` can be passed through implicit conversion. This function returns `false` for `partial_ordering::unordered`.

## Example

### SIMT programming: Keep detections meeting a confidence threshold

A thread checks one detection score. It writes 1 when the score meets or exceeds the threshold and 0 for an unordered comparison such as NaN. At threshold 0.5, scores `[0.25,0.5,0.75,NaN]` give `[0,1,1,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void keep_detection_scores(const float* scores, unsigned char* keep, unsigned count, float threshold)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_partial_order_fallback{}(scores[i], threshold);
    keep[i] = asc::std::is_gteq(order);
}
```

### SIMD programming: Generate a confidence mask per tile

Each vector core compares one tile-level confidence score with the threshold. The scalar decision selects a uniform fill value and the vector function broadcasts it into eight positions. Launch one core per tile and allocate a separate 32-byte-aligned output of eight floats per tile. At threshold 0.5, scores `[0.5,0.25,NaN]` give tiles filled with 1, 0 and 0.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_confidence_tile(__ubuf__ float* tile, float flag)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, flag, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void make_confident_tiles(__gm__ const float* scores, __gm__ float* mask,
                                                float threshold)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    const auto order = asc::std::compare_partial_order_fallback{}(scores[row], threshold);
    __ubuf__ float tile[8];
    fill_confidence_tile(tile, asc::std::is_gteq(order) ? 1.0f : 0.0f);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(mask + 8 * row, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
