# asc::std::priority_queue::reference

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

`asc::std::priority_queue::reference` denotes the writable element reference type.

Standard semantics reference: [cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue).

## Declaration

Member of: [`asc::std::priority_queue`](priority_queue.md).

```cpp
// Excerpt of the declaration inside class asc::std::priority_queue; template parameters and other members are provided by the owning class.
using reference = typename Container::reference;
```

## Constraints

- The type is taken from the same-named member of Container; the reference is valid only while the underlying element is still alive and not invalidated according to Container's rules.
- top() actually returns const_reference; no writable reference is provided through the top-of-heap interface.

## Example

Each thread schedules up to four tiles, ignoring zero and normalizing negative IDs by magnitude. Dispatch order is highest ID first. Raise the first task’s priority through a writable reference in the underlying sequence. Build the heap and read its const top. Input rows [2,5,0,3], [0,0,0,0], [-4,1,0,0] yield [12, 0, 14].

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__global__ void dispatch_priority_queue_reference(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    TileBuffer staging;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            staging.push_back(tile);
        } else if (tile < 0) {
            staging.push_back(-tile);
        }
    }
    if (!staging.empty()) {
        Tasks::reference first = staging.front();
        first += 10;
    }
    Tasks tasks(Tasks::value_compare{}, staging);
    output[row] = tasks.empty() ? 0 : tasks.top();
}
```

## Related APIs

- [`asc::std::priority_queue`](priority_queue.md)
- [API list for this header](asc_std_queue.md)
