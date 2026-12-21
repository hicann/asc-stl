# asc::std::nth_element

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

`asc::std::nth_element` rearranges the range so that the element that should appear at the specified position after sorting is placed there; it executes sequentially within the execution entity where the caller resides.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class RandomAccessIterator, class Compare>
constexpr void nth_element(
    RandomAccessIterator first, RandomAccessIterator nth, RandomAccessIterator last, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class RandomAccessIterator>
constexpr void nth_element(RandomAccessIterator first, RandomAccessIterator nth, RandomAccessIterator last);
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
| `nth` | Input | Iterator pointing to the position of this operation; the pointed-to range must remain valid during the call. |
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
| `nth` | Input | Iterator pointing to the position of this operation; the pointed-to range must remain valid during the call. |
| `last` | Input | End position of the input range, exclusive. |

## Return Value

No return value.

## Constraints

- `nth` must lie in `[first, last]`. Library assertions check that both subranges have nonnegative lengths. If `nth == last`, no elements move.
- Sequential random-access pointer, default comparison, and custom comparison cores of sort/nth_element.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT · Select the third smallest sample

Stage four local candidates in each thread and emit the selected value or count. Use one thread per row in a one-dimensional grid. Input rows `[9, 2, 6, 1], [0, 3, 0, 4]` produce `6, 3`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_nth_element(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4];
    asc::std::copy_n(row, 4, values);
    asc::std::nth_element(values, values + 2, values + 4);
    output[i] = values[2];
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
