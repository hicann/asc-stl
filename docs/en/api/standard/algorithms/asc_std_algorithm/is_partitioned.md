# asc::std::is_partitioned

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

`asc::std::is_partitioned` determines whether the range has already been partitioned by the predicate; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class InputIterator, class Predicate>
[[nodiscard]] constexpr bool is_partitioned(InputIterator first, InputIterator last, Predicate pred);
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
| Prototype 1 | `bool` | Returns `true` when the input range satisfies the property indicated by the interface name, `false` otherwise. |

## Constraints

- Uses C++17.
- Provides overloads that execute sequentially and perform no dynamic memory allocation.

## Example

### SIMT · Check active samples form a prefix

Positive samples are active. Check that all active samples precede inactive ones. Use one thread per row in a one-dimensional grid. Input rows `[3, 1, 0, -1], [1, 0, 1, 0]` produce `1, 0`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_is_partitioned(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    output[i] = asc::std::is_partitioned(row, row + 4, [](int x) { return x > 0; });
}
```

## Related APIs

- [`asc::parallel::is_partitioned`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_is_partitioned.md): Submits an asynchronous device operation using an execution policy.
