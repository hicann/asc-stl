# asc::std::equal_range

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

`asc::std::equal_range` returns the half-open subrange of elements equivalent to the target in a sorted range; it executes sequentially within the execution entity of the caller.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class ForwardIterator, class T, class Compare>
[[nodiscard]] constexpr pair<ForwardIterator, ForwardIterator> equal_range(
    ForwardIterator first, ForwardIterator last, const T& value, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
[[nodiscard]] constexpr pair<ForwardIterator, ForwardIterator> equal_range(
    ForwardIterator first, ForwardIterator last, const T& value);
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
| `value` | Input | The value to find; the boundaries of the subrange of elements equivalent to this value are returned. |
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
| `value` | Input | The value to find; the boundaries of the subrange of elements equivalent to this value are returned. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `pair<ForwardIterator, ForwardIterator>` | Returns the half-open subrange equivalent to the target value. |
| Prototype 2 | `pair<ForwardIterator, ForwardIterator>` | Returns the half-open subrange equivalent to the target value. |

Equivalence is defined by `!compare(element, value) && !compare(value, element)`;
it does not require `element == value`. With no equivalent element, both iterators
point to the insertion position, which can be inside the input range. For an empty
input, both are `first`. For random-access iterators, subtracting the returned
iterators gives the candidate count without scanning the equivalent elements.
With forward iterators, the number of comparisons is logarithmic, but the number
of iterator increments can be linear. On a filtered view, those increments may
evaluate the filter predicate.

## Constraints

- The input must be a valid range partitioned as required. Library assertions reject negative distances during bisection. The caller remains responsible for the partition property.
- The overloads execute sequentially without dynamic allocation. The SIMD and SIMT paths search for the lower and upper bounds separately.

## Example

### SIMT · Locate the entire run of equal class IDs

Input class IDs are sorted. Return the half-open interval containing class 2. Use one thread per row in a one-dimensional grid. Input rows `[1, 2, 2, 4], [3, 4, 5, 6]` produce `[1, 3], [0, 0]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void process_equal_range(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto range = asc::std::equal_range(row, row + 4, 2);
    output[2 * i] = static_cast<int>(range.first - row);
    output[2 * i + 1] = static_cast<int>(range.second - row);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
