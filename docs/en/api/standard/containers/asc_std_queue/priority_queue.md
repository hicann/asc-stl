# asc::std::priority_queue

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

Header: `<asc/std/queue>`.

`asc::std::priority_queue` accesses the underlying container by comparator-defined priority.

Standard semantics reference: [cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue).

## Declaration

```cpp
namespace asc::std {
template<class T, class Container, class Compare> class priority_queue;
} // namespace asc::std
```

## Constraints

- T and Container must be specified explicitly, and T must be the same as Container::value_type.
- The third template argument Compare may be omitted; the default comparison is equivalent to the element's less-than comparison, so the top of the heap is the largest element. Its exact type is queried through value_compare and must not be assumed to be identical to asc::std::less.
- Separate allocator construction, uses_allocator specializations, comparison operators, and explicit deduction guides are not provided.
- For device-side use, the Container, element operations, and Compare must be callable at the corresponding execution location and satisfy its non-throwing requirements; the exception behavior on Host follows the objects being called, and freedom from throwing is not promised unless noexcept is additionally declared.

## Example

### SIMT

Each thread schedules up to four tiles, ignoring zero and normalizing negative IDs by magnitude. Dispatch order is highest ID first. Report the first ID to dispatch, or zero for an empty row. Input rows [2,5,0,3], [0,0,0,0], [-4,1,0,0] yield [5, 0, 4].

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__global__ void dispatch_priority_queue(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    Tasks tasks;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            tasks.push(tile);
        } else if (tile < 0) {
            tasks.push(-tile);
        }
    }
    output[row] = tasks.empty() ? 0 : tasks.top();
}
```

### SIMD

Each core reads four signed IDs, selects the next tile (highest ID first), and broadcasts it into eight consumer shard descriptors. Ignore zero and use the magnitude of negative IDs. Align the output to 32 bytes. Rows [2,5,0,3], all zeros, and [-4,1,0,0] produce eight copies of 5, 0 and 4 respectively.

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>
#include "c_api/asc_simd.h"

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__simd_vf__ inline void fill_dispatch(__ubuf__ int* dst, int id)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t ids;
    asc_duplicate_scalar(ids, id, mask);
    asc_storealign(dst, ids, mask);
}

__global__ __vector__ void broadcast_priority_queue(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    Tasks tasks;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            tasks.push(tile);
        } else if (tile < 0) {
            tasks.push(-tile);
        }
    }
    __ubuf__ int ids[8];
    fill_dispatch(ids, tasks.empty() ? 0 : tasks.top());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, ids, sizeof(ids));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_queue.md)
