# asc::std::partial_sort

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

`asc::std::partial_sort` arranges the front portion of the range as the smallest several elements in sorted order; it executes sequentially within the execution entity where the caller resides.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class RandomAccessIterator, class Compare>
constexpr void partial_sort(
    RandomAccessIterator first, RandomAccessIterator middle, RandomAccessIterator last, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class RandomAccessIterator>
constexpr void partial_sort(RandomAccessIterator first, RandomAccessIterator middle, RandomAccessIterator last);
}  // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `RandomAccessIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Compare` | Type of the comparison object that defines the order of elements. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `middle` | Input | Iterator pointing to the position of this operation; the pointed-to range must remain valid during the call. |
| `last` | Input | End position of the input range, exclusive. |
| `compare` | Input | Comparison object used to determine the order of elements. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `RandomAccessIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `middle` | Input | Iterator pointing to the position of this operation; the pointed-to range must remain valid during the call. |
| `last` | Input | End position of the input range, exclusive. |

## Return Value

No return value.

## Constraints

- `middle` must be in `[first, last]`. Library assertions check that both lengths are nonnegative. An empty prefix is valid.
- Provides overloads that execute sequentially and perform no dynamic memory allocation.

## Example

### SIMT · Build a top-two candidate list

Read only the two lowest costs in sorted order and mark unused slots with -1. Use one thread per row in a one-dimensional grid. Input rows `[9, 2, 6, 1], [0, 3, 0, 4]` produce `[1, 2, -1, -1], [0, 0, -1, -1]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_partial_sort(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4];
    asc::std::copy_n(row, 4, values);
    asc::std::partial_sort(values, values + 2, values + 4);
    values[2] = values[3] = -1;
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
