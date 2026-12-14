# asc::std::erase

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

Header: `<asc/std/inplace_vector>`.

`asc::std::erase` currently has no free function overload accepting inplace_vector. This page keeps the original entry for compatibility notes; the member [`erase_if`](inplace_vector_erase_if.md) can be used to remove elements by condition.

## Function Prototype

This free function overload is not provided. The replacement interface is the container's member erase_if; its prototype and conditions are described on the [member page](inplace_vector_erase_if.md).

## Parameters

This page declares no free function parameters. The example calls the member erase_if on an existing container.

## Return Value

This page declares no free function return value; the replacement member erase_if returns the number of removed elements.

## Constraints

- The replacement member `erase_if` is provided from C++17 onward; both Host and device-side use must satisfy that member's non-throwing operation conditions.

- Use the linked member's predicate, element-operation, and lifetime conditions; do not call a free function that does not exist.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Use the supported erase_if member to remove zero-score routes and report the remaining count. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [3, 0, 2].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_free_erase(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    scores.erase_if([](int s) { return s == 0; });
    output[row] = static_cast<int>(scores.size());
}
```

## Related APIs

- [API list for this header](asc_std_inplace_vector.md)
