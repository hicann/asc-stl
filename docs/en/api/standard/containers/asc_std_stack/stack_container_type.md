# asc::std::stack::container_type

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

Header: `<asc/std/stack>`.

`asc::std::stack::container_type` designates the underlying container type used by the container adaptor.

Standard semantics reference: [cppreference `stack`](https://en.cppreference.com/w/cpp/header/stack).

## Declaration

Member of: [`asc::std::stack`](stack.md).

```cpp
// Excerpt of the declaration inside class asc::std::stack; template parameters and other members are provided by the owning class.
using container_type = Container;
```

## Constraints

- This alias is taken from the selected Container or Compare; querying the alias itself constructs no container and invokes no comparator.

## Example

Each thread schedules up to four tiles, ignoring zero and normalizing negative IDs by magnitude. Dispatch order is LIFO. Load the fixed-width underlying sequence, construct the dispatcher from it, and retrieve the first ID. Input rows [2,5,0,3], [0,0,0,0], [-4,1,0,0] yield [3, 0, 1].

```cpp
#include <asc/std/stack>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::stack<int, TileBuffer>;

__global__ void dispatch_stack_container_type(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    Tasks::container_type staged;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            staged.push_back(tile);
        } else if (tile < 0) {
            staged.push_back(-tile);
        }
    }
    Tasks ready(static_cast<TileBuffer&&>(staged));
    output[row] = ready.empty() ? 0 : ready.top();
}
```

## Related APIs

- [`asc::std::stack`](stack.md)
- [API list for this header](asc_std_stack.md)
