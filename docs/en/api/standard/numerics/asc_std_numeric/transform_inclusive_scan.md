# asc::std::transform_inclusive_scan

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

Apply `unary_op` to each element and combine the transformed values with `binary_op`. Each output includes the current transformed element. If an initial value is supplied, combine it with the first transformed element to obtain the first output.

This page describes the sequentially executed overloads. The Device parallel submission entry point is [`asc::parallel::transform_inclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_transform_inclusive_scan.md); for its parameters, status return, and completion conditions, see the corresponding page.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryO, class UnaryO> constexpr OutputIterator transform_inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op, UnaryO unary_op);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO, class UnaryO> constexpr OutputIterator transform_inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op, UnaryO unary_op, T init);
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
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current accumulated value and the transformed element. |
| `UnaryO` | The callable type of the unary transformation: each input element is transformed before being reduced. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which merges the current element transformed by unary_op into the accumulated value. |
| `unary_op` | Input | The unary transformation operation object, applied to each input element first before taking part in the reduction. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `T` | The type of the reduction initial value and the prefix results. |
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current accumulated value and the transformed element. |
| `UnaryO` | The callable type of the unary transformation: each input element is transformed before being reduced. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which merges the current element transformed by unary_op into the accumulated value. |
| `unary_op` | Input | The unary transformation operation object, applied to each input element first before taking part in the reduction. |
| `init` | Input | The reduction initial value, used as the starting accumulated value before the first output; it is counted into every output element. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `OutputIterator` | Returns the position just after the last written result in the output range. |
| Prototype 2 | `OutputIterator` | Returns the position just after the last written result in the output range. |

## Constraints

- `[first, last)` must be a valid readable input range; starting from `result`, the same number of results must be writable.
- `unary_op` is called first to transform the inputs, then `binary_op` is called to reduce; every output includes the transformation result at the current position.
- Prototype 1 initializes the accumulator with the first transformed element and stores it in the input iterator’s value type. In prototype 2, `init` supplies the starting value and the accumulator type. To accumulate in a wider type, pass an initial value of that type, such as `int{0}` for a sum. Each reduction result must be assignable to the accumulator.
- The operations must not modify the input range or invalidate iterators; in-place computation with `result == first` is allowed.

## Example

For a single-core launch, `out` must hold at least 10 `int` values. The input and destination each hold three ints. Each group starts with the returned pointer's distance from result (3 elements), followed by the three written values. Negate each input and include it in the running sum before writing. The first value is −2 without an initial value, or 8 when starting at 10. With one element in place, negating −4 yields 4. Including the initial 7 gives 11. The overload without an initial value returns the output start when the range is empty. Expected output in order: `[3, -2, -5, -9, 3, 8, 5, 1, 11, 1]`.

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_transform_inclusive_scan(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    int result[3] = {};
    int* end = s::transform_inclusive_scan(data, data + 3, result, s::plus<int>{}, s::negate<int>{});
    out[0] = end - result;
    out[1] = result[0];
    out[2] = result[1];
    out[3] = result[2];
    end = s::transform_inclusive_scan(data, data + 3, result, s::plus<int>{}, s::negate<int>{}, 10);
    out[4] = end - result;
    out[5] = result[0];
    out[6] = result[1];
    out[7] = result[2];
    int single[] = {-4};
    s::transform_inclusive_scan(single, single + 1, single, s::plus<int>{}, s::negate<int>{}, 7);
    out[8] = single[0];
    out[9] = s::transform_inclusive_scan(single, single, single, s::plus<int>{}, s::negate<int>{}) == single;
}
```

## Related APIs

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md): the Device execution policy that specifies the Stream, temporary storage, and execution requirements.
