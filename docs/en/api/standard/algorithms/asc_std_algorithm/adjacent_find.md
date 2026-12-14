# asc::std::adjacent_find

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

`asc::std::adjacent_find` finds the first pair of adjacent elements that satisfy the predicate and returns the position of the former one; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class ForwardIterator, class BinaryPredicate>
[[nodiscard]] constexpr ForwardIterator adjacent_find(
    ForwardIterator first, ForwardIterator last, BinaryPredicate predicate);
}  // namespace asc::std
```

This prototype applies to `C++17+` and is available in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template <class ForwardIterator>
[[nodiscard]] constexpr ForwardIterator adjacent_find(ForwardIterator first, ForwardIterator last);
}  // namespace asc::std
```

This prototype applies to `C++17+` and is available in Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `BinaryPredicate` | Callable object type that determines whether the elements satisfy the condition. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, not included. |
| `predicate` | Input | Callable object used to determine whether the elements satisfy the condition. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, not included. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `ForwardIterator` | Returns the matched position found; returns the end of the input range when there is no match. |
| Prototype 2 | `ForwardIterator` | Returns the matched position found; returns the end of the input range when there is no match. |

## Constraints

- Uses C++17.
- Supports the iterator, sentinel, and callable object overloads listed in the current version.
- The standard execution policy overloads execute sequentially.

## Example

### SIMT · Locate adjacent duplicate labels

Return the first matching neighbor position, or four when no labels repeat. Use one thread per row in a one-dimensional grid. Input rows `[1, 2, 2, 4], [1, 2, 3, 4]` produce `1, 4`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_adjacent_find(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto it = asc::std::adjacent_find(row, row + 4);
    output[i] = static_cast<int>(it - row);
}
```

## Related APIs

- [`asc::parallel::adjacent_find`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_adjacent_find.md): Submits an asynchronous device operation using an execution policy.
