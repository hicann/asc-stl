# asc::std::priority_queue::swap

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

`asc::std::priority_queue::swap` exchanges the state or elements held by two objects.

Standard semantics reference: [cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue).

## Function Prototype

Member of: [`priority_queue<T, Container, Compare>`](priority_queue.md). This member has no noexcept specification.

```cpp
constexpr void swap(priority_queue& other);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The other object whose state is exchanged with the current object; after the swap both hold the other's original state. |

## Return Value

No return value.

## Constraints

- Container must support swap; priority_queue additionally move-swaps Compare.
- For device-side use, the Container, element operations, and Compare must be callable at the corresponding execution location and satisfy its non-throwing requirements; the exception behavior on Host follows the objects being called, and freedom from throwing is not promised unless noexcept is additionally declared.

## Example

Each thread schedules up to four tiles, ignoring zero and normalizing negative IDs by magnitude. Dispatch order is highest ID first. Swap the loaded tasks into the dispatch stage and retrieve its next tile ID. Input rows [2,5,0,3], [0,0,0,0], [-4,1,0,0] yield [5, 0, 4].

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__global__ void dispatch_priority_queue_swap(const int* input, int* output, unsigned count)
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
    Tasks ready;
    tasks.swap(ready);
    output[row] = ready.empty() ? 0 : ready.top();
}
```

## Related APIs

- [`asc::std::priority_queue`](priority_queue.md)
- [API list for this header](asc_std_queue.md)
