# asc::std::count_if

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

`asc::std::count_if` counts the elements in the range that satisfy the predicate; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class InputIterator, class Predicate>
[[nodiscard]] constexpr typename asc::std::iterator_traits<InputIterator>::difference_type count_if(
    InputIterator first, InputIterator last, Predicate pred);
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
| Prototype 1 | `typename asc::std::iterator_traits<InputIterator>::difference_type` | Returns the number of elements in the input range that match the target value or satisfy the predicate. |

## Constraints

- Uses C++17.
- Supports the iterator, sentinel, and callable object overloads listed in the current version.
- The standard execution policy overloads execute sequentially.

## Example

### SIMT · Count active channels

Count positive activations. Use one thread per row in a one-dimensional grid. Input rows `[-1, 2, 0, 3], [0, 0, -2, 0]` produce `2, 0`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_count_if(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    output[i] = static_cast<int>(asc::std::count_if(row, row + 4, [](int x) { return x > 0; }));
}
```

## Related APIs

- [`asc::parallel::count_if`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_count_if.md): Submits an asynchronous device operation using an execution policy.
