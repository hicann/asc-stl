# asc::std::inclusive_scan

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

Combine the input elements in order and write the running value after each element. Addition is the default. The caller can also supply an operation and an initial value.

This page describes the sequentially executed overloads. The Device parallel submission entry point is [`asc::parallel::inclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_inclusive_scan.md); for its parameters, status return, and completion conditions, see the corresponding page.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op, T init);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results including the current item as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `T` | The type of the reduction initial value and the prefix results. |
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results including the current item as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |
| `init` | Input | The reduction initial value, used as the starting accumulated value before the first output; it is counted into every output element. |

### Parameters of Prototype 3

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
| Prototype 3 | `OutputIterator` | Returns the position just after the last written result in the output range. |

## Constraints

- `[first, last)` must be a valid readable input range; starting from `result`, the same number of results must be writable.
- Each output includes the input at the current position; when an initial value is present, `init` is merged first, and when absent, the reduction starts from the first input element.
- The operation results must be assignable back to the accumulation type; custom operations must not modify the input range or invalidate iterators. In-place computation with `result == first` is allowed.

## Example

For a single-core launch, `out` must hold at least 16 `int` values. The input and destination each hold three ints. Each group starts with the returned pointer's distance from result (3 elements), followed by the three written values. Each prefix includes the current element. The calls compute running sums, running products, and running products starting from 10. The in-place scan starts at 4 and includes each new input before writing the sum. Its last value is 0. An empty input returns the original output pointer. Expected output in order: `[3, 2, 5, 9, 3, 2, 6, 24, 3, 20, 60, 240, 2, 5, 0, 1]`.

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_inclusive_scan(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    int result[3] = {};
    int* end = s::inclusive_scan(data, data + 3, result);
    out[0] = end - result;
    out[1] = result[0];
    out[2] = result[1];
    out[3] = result[2];
    end = s::inclusive_scan(data, data + 3, result, s::multiplies<int>{});
    out[4] = end - result;
    out[5] = result[0];
    out[6] = result[1];
    out[7] = result[2];
    end = s::inclusive_scan(data, data + 3, result, s::multiplies<int>{}, 10);
    out[8] = end - result;
    out[9] = result[0];
    out[10] = result[1];
    out[11] = result[2];
    int same[] = {-2, 3, -5};
    s::inclusive_scan(same, same + 3, same, s::plus<int>{}, 4);
    out[12] = same[0];
    out[13] = same[1];
    out[14] = same[2];
    out[15] = s::inclusive_scan(same, same, same) == same;
}
```

## Related APIs

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md): the Device execution policy that specifies the Stream, temporary storage, and execution requirements.
