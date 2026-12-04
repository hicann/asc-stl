# asc::std::partial_sum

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

Header: `<asc/std/numeric>`.

Write the first element, then write the running sum after each subsequent element. Pass `binary_op` to use another operation in place of addition.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryOperation> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op);
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `BinaryOperation` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element and returns the new partial sum. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results as binary_op(current partial sum, current element); the overload omitting this parameter uses `operator+`. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `OutputIterator` | Returns the position just after the last written result in the output range. |
| Prototype 2 | `OutputIterator` | Returns the position just after the last written result in the output range. |

## Constraints

- `[first, last)` must be a valid readable input range; starting from `result`, the same number of results must be writable.
- The first output is the first input element; subsequent outputs merge the current accumulated value and the input element in order using `operator+` or `binary_op`.
- The operation results must be assignable to the value type of the input elements; the operations must not modify the input range or invalidate iterators. In-place computation with `result == first` is allowed.

## Example

For a single-core launch, `out` must hold at least 12 `int` values. The input and destination each hold three ints. Each group starts with the returned pointer's distance from result (3 elements), followed by the three written values. The default writes each running sum. Multiplication makes the third value 2×3×4. The in-place prefix sums for −2, 3 and −5 are −2, 1 and −4. On an empty range the output pointer stays at the start. Expected output in order: `[3, 2, 5, 9, 3, 2, 6, 24, -2, 1, -4, 1]`.

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_partial_sum(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    int result[3] = {};
    int* end = s::partial_sum(data, data + 3, result);
    out[0] = end - result;
    out[1] = result[0];
    out[2] = result[1];
    out[3] = result[2];
    end = s::partial_sum(data, data + 3, result, s::multiplies<int>{});
    out[4] = end - result;
    out[5] = result[0];
    out[6] = result[1];
    out[7] = result[2];
    int same[] = {-2, 3, -5};
    s::partial_sum(same, same + 3, same);
    out[8] = same[0];
    out[9] = same[1];
    out[10] = same[2];
    out[11] = s::partial_sum(same, same, same) == same;
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
