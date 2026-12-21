# asc::std::strcmp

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

`asc::std::strcmp` compares two narrow strings character by character.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr int strcmp(const char* left, const char* right);
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Address of the first byte of the left narrow string to compare, null-terminated. |
| `right` | Input | Address of the first byte of the right narrow string to compare, null-terminated. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns a comparison result less than, equal to, or greater than zero, indicating that the left sequence is less than, equal to, or greater than the right sequence, respectively. |

## Constraints

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Each input must contain a terminating null within readable memory. A string can be compared with itself or a suffix. The first differing characters are ordered as unsigned char. Use the sign of the result.

## Example

### SIMT programming: Select a path by its full layout name

Launch a one-dimensional grid covering `count` records, one record per active thread. Each eight-byte slot contains a terminated layout name. Choose a path only if the full name matches; write zero for an unknown name. `["NCHW","NHWC","NCH",""]` produces `[1,2,0,0]`.

```cpp
#include <asc/std/cstring>

__global__ void route_tensor_layout(const char* layouts, unsigned* routes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto layout = layouts + 8 * i;
    routes[i] = asc::std::strcmp(layout, "NCHW") == 0 ? 1u
              : asc::std::strcmp(layout, "NHWC") == 0 ? 2u : 0u;
}
```

### SIMD programming: select an activation floor by tile tag

Each complete tile contains eight floats and has a two-byte tag. Control code reads the tag into a terminated local array and compares it with `"R+"` to choose a floor of zero or −1. The vector function applies that floor to the whole tile. Use separate 32-byte-aligned input and output buffers and one core per tile. Input `[-2,-1,0,2,…]` produces `[0,0,0,2,…]` for `"R+"` and `[-1,-1,0,2,…]` for other tags.

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void floor_tile(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void apply_tagged_floor(__gm__ float* input, __gm__ char* tags, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const char tag[] = {tags[2 * id], tags[2 * id + 1], '\0'};
    const char relu[] = {'R', '+', '\0'};
    const float floor = asc::std::strcmp(tag, relu) == 0 ? 0.0f : -1.0f;
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    floor_tile(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
