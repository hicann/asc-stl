# asc::std::partition_point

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

`asc::std::partition_point` returns the boundary position between the two groups of a partitioned range; it executes sequentially within the execution entity where the caller resides.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

```cpp
namespace asc::std {
template <class ForwardIterator, class Predicate>
[[nodiscard]] constexpr ForwardIterator partition_point(ForwardIterator first, ForwardIterator last, Predicate pred);
}  // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Predicate` | Type of the callable object that determines whether an element satisfies the condition. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, exclusive. |
| `pred` | Input | Callable object used to determine whether an element satisfies the condition. |

## Return Value

| Return type | Description |
| --- | --- |
| `ForwardIterator` | Returns the boundary position of the partitioned range. |

## Constraints

- The input must be a valid range partitioned as required. Library assertions reject negative distances during bisection. The caller remains responsible for the partition property.
- Provides overloads that execute sequentially and perform no dynamic memory allocation.

## Example

### SIMT · Measure the active prefix of a grouped batch

Positive workloads precede nonpositive ones. Return the first position outside the positive partition. Use one thread per row in a one-dimensional grid. Input rows `[3, 1, 0, -1], [1, 2, 3, 4]` produce `2, 4`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_partition_point(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto it = asc::std::partition_point(row, row + 4, [](int x) { return x > 0; });
    output[i] = static_cast<int>(it - row);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
