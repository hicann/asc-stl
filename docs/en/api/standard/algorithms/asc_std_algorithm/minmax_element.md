# asc::std::minmax_element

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

`asc::std::minmax_element` returns the positions of the smallest and largest elements in the range at the same time; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class ForwardIterator, class Compare>
[[nodiscard]] constexpr pair<ForwardIterator, ForwardIterator> minmax_element(
    ForwardIterator first, ForwardIterator last, Compare comp);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class ForwardIterator>
[[nodiscard]] constexpr pair<ForwardIterator, ForwardIterator> minmax_element(
    ForwardIterator first, ForwardIterator last);
}  // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Compare` | Comparison object type that defines the ordering of the elements. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, not included. |
| `comp` | Input | Comparison object used to determine the ordering of the elements. |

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
| Prototype 1 | `pair<ForwardIterator, ForwardIterator>` | Returns the positions of the smallest and largest elements respectively. |
| Prototype 2 | `pair<ForwardIterator, ForwardIterator>` | Returns the positions of the smallest and largest elements respectively. |

## Constraints

- Returns {first, first} for an empty range; for a non-empty range, returns the position of the first occurrence of the minimum and the last occurrence of the maximum.

- Provides overloads that execute sequentially and perform no dynamic memory allocation.

## Example

### SIMT · Locate the minimum and maximum in a window

Return the minimum and maximum channel indices in each row. Use one thread per row in a one-dimensional grid. Input rows `[4, 1, 2, 5], [7, 9, 3, 4]` produce `[1, 3], [2, 1]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void process_minmax_element(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto positions = asc::std::minmax_element(row, row + 4);
    output[2 * i] = static_cast<int>(positions.first - row);
    output[2 * i + 1] = static_cast<int>(positions.second - row);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)

[Complete usage example](../../../../../../examples/standard/array_statistics/README_en.md).
