# asc::std::all_of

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

Header: `<asc/std/algorithm>`.

`asc::std::all_of` checks whether every element in the range satisfies the predicate; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class InputIterator, class Predicate>
[[nodiscard]] constexpr bool all_of(InputIterator first, InputIterator last, Predicate pred);
}  // namespace asc::std
```

This prototype applies to `C++17+` and is available in Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | Iterator type used to read the elements of the input range; must satisfy the traversal capability required by the prototype. |
| `Predicate` | Callable object type that determines whether the elements satisfy the condition. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, not included. |
| `pred` | Input | Callable object used to determine whether the elements satisfy the condition. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `bool` | Returns `true` if every element satisfies `pred`, including for an empty range. |

## Constraints

`[first, last)` must be a valid input range. The predicate takes one element and returns a value convertible to `bool`. The function returns `false` at the first element that fails the predicate. An empty range returns `true` without calling the predicate.

## Example

### SIMT programming: mark valid detection boxes

Detection postprocessing discards boxes with out-of-range coordinates or nonpositive width or height. The contiguous `float` input `boxes` has shape `[count, 4]`. Each row stores the normalized left, top, right and bottom coordinates of a box. The separate output buffer `valid` holds one `unsigned` per box.

Launch a one-dimensional grid with at least `count` threads. Each thread processes one box. It calls `asc::std::all_of` to check the four coordinates in sequence against the closed interval `[0, 1]`, then checks for positive width and height. It writes 1 for a valid box and 0 otherwise. Threads beyond `count` return before accessing memory.

```cpp
#include <asc/std/algorithm>

__global__ void mark_valid_boxes(const float* boxes, unsigned* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float* box = boxes + 4 * i;
    const bool in_bounds = asc::std::all_of(box, box + 4, [](float x) {
        return x >= 0.0f && x <= 1.0f;
    });
    valid[i] = in_bounds && box[0] < box[2] && box[1] < box[3];
}
```

| Input box (left, top, right, bottom) | Output | Reason |
| --- | --- | --- |
| `[0, 0, 1, 1]` | 1 | Covers the image. Both endpoints are allowed. |
| `[0, 0, 1.25, 1]` | 0 | The right edge exceeds 1. |
| `[0.75, 0, 0.5, 1]` | 0 | All coordinates are in range, but the right edge is left of the left edge. |
| `[0.25, 0.25, 0.75, 0.75]` | 1 | The coordinates are in range and both dimensions are positive. |

## Related APIs

- [`asc::parallel::all_of`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_all_of.md): Submits an asynchronous device operation using an execution policy.
