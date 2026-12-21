# asc::std::binary_search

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

`asc::std::binary_search` determines whether an element equivalent to the target exists in a sorted range; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class ForwardIterator, class T, class Compare>
[[nodiscard]] constexpr bool binary_search(
    ForwardIterator first, ForwardIterator last, const T& value, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
[[nodiscard]] constexpr bool binary_search(ForwardIterator first, ForwardIterator last, const T& value);
}  // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `T` | Type of the value to find; must be usable as an argument of compare for comparison with the elements. |
| `Compare` | Comparator type; invoked in the form compare(a, b), returns bool and must satisfy strict weak ordering. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the sorted input range. |
| `last` | Input | End position of the sorted input range, not included. |
| `value` | Input | The value to find; determines whether an element equivalent to this value exists in the range. |
| `compare` | Input | Comparator; invoked in the form compare(a, b), returns bool, where true means a is ordered before b; must satisfy strict weak ordering and be consistent with the ordering rule of the range. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `T` | Type of the input range elements or of the values participating in the operation. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the sorted input range. |
| `last` | Input | End position of the sorted input range, not included. |
| `value` | Input | The value to find; determines whether an element equivalent to this value exists in the range. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `bool` | Returns `true` when the condition holds, `false` otherwise. |
| Prototype 2 | `bool` | Returns `true` when the condition holds, `false` otherwise. |

## Constraints

- The input must be a valid range partitioned as required. Library assertions reject negative distances during bisection. The caller remains responsible for the partition property.
- Provides overloads that execute sequentially and perform no dynamic memory allocation.

## Example

### SIMT · Query a sorted label dictionary

Look up label 5 in each sorted row. Use one thread per row in a one-dimensional grid. Input rows `[1, 3, 5, 5], [1, 2, 4, 6]` produce `1, 0`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_binary_search(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    output[i] = asc::std::binary_search(row, row + 4, 5);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
